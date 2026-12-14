#include "Actors/TurretPawn.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/Character.h"
#include "Engine/World.h"
#include "TimerManager.h"
#include "MyCharacter.h"

ATurretPawn::ATurretPawn()
{
	PrimaryActorTick.bCanEverTick = true;

	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	SetRootComponent(SceneRoot);

	TurretMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("TurretSKMesh"));
	TurretMesh->SetupAttachment(SceneRoot);

}

void ATurretPawn::BeginPlay()
{
	Super::BeginPlay();


	if (FireInterval > 0.0f)
	{
		GetWorldTimerManager().SetTimer(
			FireTimerHandle,
			this,
			&ATurretPawn::Fire,
			FireInterval,
			true
		);
	}
}

void ATurretPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	UpdateAimAndBeam(DeltaTime);
}

void ATurretPawn::Fire()
{

	// GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Red, TEXT("Turret fire"));
	
	bIsFiring = true;

	FHitResult HitResult;
	FVector EndPoint = FVector::ZeroVector;
	if (PerformAimTrace(HitResult, EndPoint))
	{
		if (AMyCharacter* MyChar = Cast<AMyCharacter>(HitResult.GetActor()))
		{
			if (HitResult.GetComponent() == MyChar->GetMesh())
			{
				MyChar->GetShot();
			}
		}
	}

	GetWorldTimerManager().SetTimer(
		FlashTimerHandle,
		this,
		&ATurretPawn::ResetBeamColor,
		RedFlashDuration,
		false
	);
}

void ATurretPawn::ResetBeamColor()
{
	bIsFiring = false;
}


FTransform ATurretPawn::GetMuzzleWorldTransform()
{
	if (TurretMesh && MuzzleSocketName != NAME_None && TurretMesh->DoesSocketExist(MuzzleSocketName))
	{
		return TurretMesh->GetSocketTransform(MuzzleSocketName, RTS_World);
	}
	if (!TurretMesh || !TurretMesh->DoesSocketExist(MuzzleSocketName)) {
		GEngine->AddOnScreenDebugMessage(-1, 1.f, FColor::Red, TEXT("Turret mesh or Muzzle Socket does not exist"));
	}

	return TurretMesh ? TurretMesh->GetComponentTransform() : GetActorTransform();
}


void ATurretPawn::UpdateAimAndBeam(float DeltaTime)
{
	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	FHitResult HitResult;
	FVector EndPoint = FVector::ZeroVector;
	PerformAimTrace(HitResult, EndPoint);

	if (EndPoint.IsNearlyZero())
	{
		return;
	}

	CurrentEndPoint = EndPoint;
	const FVector Start = GetMuzzleWorldTransform().GetLocation();

	const FColor BeamColor = bIsFiring ? FiringBeamColor : IdleBeamColor;
	const float Thickness = bIsFiring ? BeamFiringThickness : BeamThickness;

	DrawDebugLine(
		World,
		Start,
		CurrentEndPoint,
		BeamColor,
		false,
		-1.0f,
		0,
		Thickness
	);
}

bool ATurretPawn::PerformAimTrace(FHitResult& OutHitResult, FVector& OutEndPoint)
{
	OutEndPoint = FVector::ZeroVector;

	UWorld* World = GetWorld();
	APawn* PlayerPawn = World ? UGameplayStatics::GetPlayerPawn(World, 0) : nullptr; // Solo un psicopata haría esta línea
	if (!World || !PlayerPawn)
	{

		GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Red, TEXT("Failed getting world or player pawn"));
		return false;
	}

	FTransform MuzzleTransform = GetMuzzleWorldTransform();
	FVector Start = MuzzleTransform.GetLocation();
	FVector AimDirection = MuzzleTransform.GetRotation().GetForwardVector().GetSafeNormal();
	FVector End = Start + (AimDirection * MaxBeamRange);

	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(this);


	const bool bHit = World->LineTraceSingleByChannel(
		OutHitResult,
		Start,
		End,
		ECC_Visibility, // o tu canal personalizado si ya lo cambiaste
		QueryParams
	);

	OutEndPoint = bHit ? OutHitResult.ImpactPoint : End;
	return bHit;
}