#include "Actors/PortalActor.h"
#include "GameFramework/Character.h"
#include "GameFramework/PlayerController.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraSystem.h"

// Sets default values
APortalActor::APortalActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

void APortalActor::ThrowParticles()
{
    if (!NiagaraFXAsset) return;

    // Calcular posición de salida frente al portal
    FVector SpawnLocation = GetActorTransform().TransformPosition(SpawnOffset);
    FRotator SpawnRotation = GetActorRotation();

    // Spawnea el efecto Niagara en el mundo de forma totalmente independiente
    UNiagaraComponent* NiagaraComp = UNiagaraFunctionLibrary::SpawnSystemAtLocation(
        GetWorld(),
        NiagaraFXAsset,
        SpawnLocation,
        SpawnRotation,
        FVector(1.0f),      // Escala (Scale)
        true,               // Auto Destroy, si está configurado en el niagara system
        true,               // Auto Activate (Empieza a emitir de inmediato)
        ENCPoolMethod::None,
        true
    );

    // Forzar destruccion particles
    if (NiagaraComp)
    {
        FTimerHandle ParticleDestroyTimer;
        GetWorld()->GetTimerManager().SetTimer(ParticleDestroyTimer, [NiagaraComp]()
            {
                if (IsValid(NiagaraComp))
                {
                    NiagaraComp->DestroyComponent();
                }
            }, 2.0f, false);
    }
}


void APortalActor::TrySetPlayerActiveTo(AActor* Interactor, bool active) {
    if (!Interactor) return;

    ACharacter* Character = Cast<ACharacter>(Interactor);
    if (!Character)
    {
        FString Msg = FString::Printf(TEXT("Fallo en teleport: %s no es un ACharacter"), *Interactor->GetName());
        GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Yellow, Msg);
        return;
    }

    APlayerController* PC = Cast<APlayerController>(Character->GetController());
    if (!PC)
    {
        GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Orange, TEXT("Fallo en teleport: El personaje no tiene PlayerController activo"));
        return;
    }

    if (active)
    {
        Character->EnableInput(PC);
    }
    else {
        Character->DisableInput(PC);
    }
    

}
void APortalActor::Interact_Implementation(AActor* Interactor)
{
	
    GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Magenta, TEXT("Portal activated"));
	// Teleport del jugador 

    TrySetPlayerActiveTo(Interactor, false);
    
    ThrowParticles();
    DestinePortal->ThrowParticles();



    // Opcional para seguridad por si el interactor se destruye durante la corutina seria usar weakinteractor en lugar de interactor:
    // TWeakObjectPtr<AActor> WeakInteractor(Interactor);


    // Temporizador de 1 segundo antes de ejecutar el teletransporte
    GetWorld()->GetTimerManager().SetTimer(TeleportTimerHandle, [this, Interactor]()
    {
        if (IsValid(Interactor) && DestinePortal)
        {

            Interactor->SetActorLocation(DestinePortal->GetActorLocation());
            TrySetPlayerActiveTo(Interactor, true);
            TryFadeOnPlayer(Interactor, 0.0f, 1.0f, TeleportDelay);
        }
    }, 1.f, false);
    


	// Some Animacion de materiales

    TryFadeOnPlayer(Interactor, 1.0f, 0.0f, TeleportDelay);

}


// Called when the game starts or when spawned
void APortalActor::BeginPlay()
{
	Super::BeginPlay();
	
}

bool APortalActor::TryFadeOnPlayer(AActor* PlayerActor, float StartOpacity, float TargetOpacity, float Duration)
{
    if (!IsValid(PlayerActor))
    {
        return false;
    }
    GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Green, TEXT("Haciendo fade"));

    USkeletalMeshComponent* SkelMesh = PlayerActor->FindComponentByClass<USkeletalMeshComponent>();
    if (!SkelMesh || !SkelMesh->GetMaterial(MaterialSlotIndex))
    {
        GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Red, TEXT("No se ha encontrado el material en el skeletal mesh"));
        return false;
    }

    // Obtener o crear la instancia dinámica en el slot configurado
    ActiveDynamicMaterial = SkelMesh->CreateDynamicMaterialInstance(MaterialSlotIndex);
    if (!IsValid(ActiveDynamicMaterial))
    {
        GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Red, TEXT("No se ha podido crear dynamic material instance en el player"));

        return false;
    }

    // Si la duración es 0 o menor, aplicar el valor directamente sin timer
    if (Duration <= KINDA_SMALL_NUMBER)
    {
        ActiveDynamicMaterial->SetScalarParameterValue(OpacityParamName, TargetOpacity);
        return true;
    }

    // Reiniciar estado del timer
    GetWorld()->GetTimerManager().ClearTimer(FadeTimerHandle);
    FadeElapsedTime = 0.0f;
    ActiveDynamicMaterial->SetScalarParameterValue(OpacityParamName, StartOpacity);

    const float UpdateInterval = 0.016f; // ~60 FPS

    GetWorld()->GetTimerManager().SetTimer(FadeTimerHandle, [this, StartOpacity, TargetOpacity, Duration, UpdateInterval]()
    {
        FadeElapsedTime += UpdateInterval;
        const float Alpha = FMath::Clamp(FadeElapsedTime / Duration, 0.0f, 1.0f);
        const float CurrentOpacity = FMath::Lerp(StartOpacity, TargetOpacity, Alpha);

        if (IsValid(ActiveDynamicMaterial))
        {
            ActiveDynamicMaterial->SetScalarParameterValue(OpacityParamName, CurrentOpacity);
        }

        if (Alpha >= 1.0f)
        {
            GetWorld()->GetTimerManager().ClearTimer(FadeTimerHandle);
        }
    }, UpdateInterval, true);

    return true;
}

// Called every frame
void APortalActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}


