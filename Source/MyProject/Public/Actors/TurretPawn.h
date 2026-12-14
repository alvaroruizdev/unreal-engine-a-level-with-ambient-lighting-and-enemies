#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "TurretPawn.generated.h"

class USceneComponent;
class USkeletalMeshComponent;
class AMyCharacter;


UCLASS()
class MYPROJECT_API ATurretPawn : public APawn
{
	GENERATED_BODY()

public:
	ATurretPawn();

	virtual void Tick(float DeltaTime) override;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Turret")
	TObjectPtr<USceneComponent> SceneRoot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Turret")
	TObjectPtr<USkeletalMeshComponent> TurretMesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Turret")
	FName MuzzleSocketName = TEXT("MuzzleSocket");



	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Turret")
	float FireInterval = 2.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Turret")
	float RedFlashDuration = 0.15f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Turret")
	float MaxBeamRange = 3000.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Turret")
	float BeamThickness = 1.5f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Turret")
	float BeamFiringThickness = 4.5f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Turret")
	FColor IdleBeamColor = FColor(140, 13, 255, 255);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Turret")
	FColor FiringBeamColor = FColor::Red;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Turret")
	FName ColorParameterName = TEXT("BeamColor");

private:
	FTransform GetMuzzleWorldTransform();
	void Fire();
	void ResetBeamColor();
	void UpdateAimAndBeam(float DeltaTime);
	bool PerformAimTrace(FHitResult& OutHitResult, FVector& OutEndPoint);

	FTimerHandle FireTimerHandle;
	FTimerHandle FlashTimerHandle;


	bool bIsFiring = false;
	FVector CurrentEndPoint = FVector::ZeroVector;
};