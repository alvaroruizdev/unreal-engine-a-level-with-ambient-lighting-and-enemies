

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interactuable.h"
#include "PortalActor.generated.h"

class UNiagaraSystem;

UCLASS()
class MYPROJECT_API APortalActor : public AActor, public IInteractuable
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	APortalActor();
	
	virtual void Interact_Implementation(AActor* Interactor) override;

	void ThrowParticles();
	UPROPERTY(EditAnywhere, Category = "PortalSettings")
	class UNiagaraSystem* NiagaraFXAsset;

	UPROPERTY(EditAnywhere, Category = "PortalSettings")
	APortalActor* DestinePortal;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PortalSettings")
	FVector SpawnOffset = FVector(0.0f, 0.0f, 100.0f);

	// Fade out player system
	UPROPERTY(EditAnywhere, Category = "PortalSettings|Fade")
	int32 MaterialSlotIndex = 0;

	UPROPERTY(EditAnywhere, Category = "PortalSettings|Fade")
	FName OpacityParamName = TEXT("Opacity");

	UPROPERTY(EditAnywhere, Category = "PortalSettings|Fade")
	float TeleportDelay = 1.0f;


protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	void TrySetPlayerActiveTo(AActor* Interactor, bool active);
	FTimerHandle TeleportTimerHandle;

	// Fade stuff
	FTimerHandle FadeTimerHandle;
	float FadeElapsedTime = 0.0f;
	UPROPERTY()
	UMaterialInstanceDynamic* ActiveDynamicMaterial;
	bool TryFadeOnPlayer(AActor* PlayerActor, float StartOpacity, float TargetOpacity, float Duration);


public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	
	
};
