

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BasicActor.generated.h"

UCLASS()
class MYPROJECT_API ABasicActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ABasicActor();

	void GetHit();
	virtual void Tick(float DeltaTime) override;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	float life = 100.0f;
	float lifePerHit = 35.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* MeshComp;

	UPROPERTY(EditAnywhere, Category = "Hit Effect")
	float timeInHitState = 0.5f;
	float timeSinceLastHit = 999.f;



	void SetMatToRed();
	void ResetMat();
	
};
