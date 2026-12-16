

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

	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Can")
	float life = 100.0f;

	float lifePerHit = 35.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Can")
	UStaticMeshComponent* MeshComp;

	UPROPERTY(EditAnywhere, Category = "Can")
	float timeInHitState = 0.5f;
	float timeSinceLastHit = 999.f;

	void SetMatToRed();
	void ResetMat();

private:
	const int TOTAL_CANS = 4;
	static int RemainingCans;
	
};
