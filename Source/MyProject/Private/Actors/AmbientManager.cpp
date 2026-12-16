#include "Actors/AmbientManager.h"
#include "Engine/DirectionalLight.h"
#include "Engine/ExponentialHeightFog.h"
#include "Components/ExponentialHeightFogComponent.h"
#include "NiagaraSystem.h"
#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "Components/SceneComponent.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/Pawn.h"
#include "TimerManager.h"

AAmbientManager::AAmbientManager()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AAmbientManager::BeginPlay()
{
	Super::BeginPlay();

	if (!Enabled) return;

	ResolveSceneReferences();

	if (DirectionalLightActor)
	{
		const FRotator CurrentRot = DirectionalLightActor->GetActorRotation();
		InitialPitch = CurrentRot.Pitch;
		InitialYaw = CurrentRot.Yaw;
	}

	if (HeightFogActor && HeightFogActor->GetComponent())
	{
		InitialFogDensity = HeightFogActor->GetComponent()->FogDensity;
	}

}

void AAmbientManager::ResolveSceneReferences()
{
	if (!DirectionalLightActor)
	{
		DirectionalLightActor = Cast<ADirectionalLight>(
			UGameplayStatics::GetActorOfClass(GetWorld(), ADirectionalLight::StaticClass())
		);
	}

	if (!HeightFogActor)
	{
		HeightFogActor = Cast<AExponentialHeightFog>(
			UGameplayStatics::GetActorOfClass(GetWorld(), AExponentialHeightFog::StaticClass())
		);
	}
}

void AAmbientManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!Enabled) return;

	if (DayLength <= KINDA_SMALL_NUMBER) return;
	

	ElapsedCycleTime += DeltaTime;

	// Detectar reinicio del ciclo completo
	if (ElapsedCycleTime >= DayLength)
	{
		ElapsedCycleTime = FMath::Fmod(ElapsedCycleTime, DayLength);
		bFogTriggeredThisCycle = false;
		bFogEndTriggeredThisCycle = false;
	}

	const float CycleAlpha = FMath::Clamp(ElapsedCycleTime / DayLength, 0.0f, 1.0f);

	UpdateSunCycle(DeltaTime, CycleAlpha);
	EvaluateFogTrigger(ElapsedCycleTime);
	EvaluateRainWindow(ElapsedCycleTime);

}

void AAmbientManager::UpdateSunCycle(float DeltaTime, float CycleAlpha)
{
	if (!DirectionalLightActor)
	{
		return;
	}

	// 1. Giro completo en Yaw (World Rotation) a lo largo de DayLength
	const float YawDelta = 360.0f * (DeltaTime / DayLength);
	DirectionalLightActor->AddActorWorldRotation(FRotator(0.0f, YawDelta, 0.0f));

	// 2. Movimiento armónico del Pitch en función del Yaw actual + offset
	FRotator CurrentRot = DirectionalLightActor->GetActorRotation();
	const float AngleRad = FMath::DegreesToRadians(CurrentRot.Yaw + PitchPhaseOffset);

	// 1.0f cuando AngleRad = 0 (mínimo del Pitch), 0.0f a 180 grados (máximo / inicial)
	const float MinPitchFactor = 0.5f * (1.0f + FMath::Cos(AngleRad));
	CurrentRot.Pitch = FMath::Lerp(InitialPitch, MinPitch, MinPitchFactor);

	DirectionalLightActor->SetActorRotation(CurrentRot);
}

void AAmbientManager::EvaluateFogTrigger(float TimeInCycle)
{
	if (StartsFogAt < 0.0f || !HeightFogActor || !HeightFogActor->GetComponent())
	{
		return;
	}

	if (!bFogTriggeredThisCycle && TimeInCycle >= StartsFogAt)
	{
		bFogTriggeredThisCycle = true;
		BeginFogDensityTransition(FogMaxDensity);
	}

	if (!bFogEndTriggeredThisCycle && StopFogAt >= 0.0f && TimeInCycle >= StopFogAt)
	{
		bFogEndTriggeredThisCycle = true;
		BeginFogDensityTransition(InitialFogDensity);
	}
}

void AAmbientManager::BeginFogDensityTransition(float TargetDensity)
{
	UExponentialHeightFogComponent* FogComp = HeightFogActor ? HeightFogActor->GetComponent() : nullptr;
	if (!FogComp)
	{
		return;
	}

	FogStartDensity = FogComp->FogDensity;
	FogTargetDensity = TargetDensity;
	FogTransitionElapsed = 0.0f;

	GetWorldTimerManager().ClearTimer(FogTimerHandle);
	GetWorldTimerManager().SetTimer(
		FogTimerHandle,
		this,
		&AAmbientManager::StepFogTransition,
		FogTimerInterval,
		true
	);
}

void AAmbientManager::StepFogTransition()
{
	UExponentialHeightFogComponent* FogComp = HeightFogActor ? HeightFogActor->GetComponent() : nullptr;
	if (!FogComp)
	{
		GetWorldTimerManager().ClearTimer(FogTimerHandle);
		return;
	}

	FogTransitionElapsed += FogTimerInterval;
	const float Alpha = FMath::Clamp(FogTransitionElapsed / FMath::Max(FogTransitionTime, 0.01f), 0.0f, 1.0f);

	const float NewDensity = FMath::Lerp(FogStartDensity, FogTargetDensity, Alpha);
	FogComp->SetFogDensity(NewDensity);

	if (Alpha >= 1.0f)
	{
		GetWorldTimerManager().ClearTimer(FogTimerHandle);
	}
}

void AAmbientManager::EvaluateRainWindow(float TimeInCycle)
{
	bool bShouldRain = false;

	if (StartsRainAt <= StopRainingAt)
	{
		bShouldRain = (TimeInCycle >= StartsRainAt) && (TimeInCycle < StopRainingAt);
	}
	else
	{
		bShouldRain = (TimeInCycle >= StartsRainAt) || (TimeInCycle < StopRainingAt);
	}

	if (bShouldRain && !ActiveRainComponent)
	{
		SpawnRainOnPlayer();
	}
	else if (!bShouldRain && ActiveRainComponent)
	{
		DestroyActiveRain();
	}
}

void AAmbientManager::SpawnRainOnPlayer()
{
	if (!RainSystemAsset)
	{
		return;
	}

	APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);
	USceneComponent* AttachTarget = PlayerPawn ? PlayerPawn->GetRootComponent() : nullptr;
	if (!AttachTarget)
	{
		return;
	}

	ActiveRainComponent = UNiagaraFunctionLibrary::SpawnSystemAttached(
		RainSystemAsset,
		AttachTarget,
		NAME_None,
		FVector(0.0f, 0.0f, RainZOffset),
		FRotator::ZeroRotator,
		EAttachLocation::SnapToTarget,
		false, // bAutoDestroy: lo destruimos nosotros al cortar la ventana de lluvia
		true,  // bAutoActivate
		ENCPoolMethod::None,
		true   // bPreCullCheck
	);

	if (ActiveRainComponent)
	{
		ActiveRainComponent->SetUsingAbsoluteScale(true); // Equivale a Keep World Scale
	}
}

void AAmbientManager::DestroyActiveRain()
{
	if (ActiveRainComponent)
	{
		ActiveRainComponent->DestroyComponent();
		ActiveRainComponent = nullptr;
	}
}