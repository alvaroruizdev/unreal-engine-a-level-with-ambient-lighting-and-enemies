

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interactuable.h"

#include "DoorActor.generated.h"

UCLASS()
class MYPROJECT_API ADoorActor : public AActor, public IInteractuable
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ADoorActor();

	virtual void Interact_Implementation(AActor* Interactor) override;

protected:
	UPROPERTY(EditAnywhere, Category = "DoorSettings")
	FVector DoorMovementOffset;

	UPROPERTY(EditAnywhere, Category = "DoorSettings")
	float doorSpeed;

	FVector TargetPosition;

	bool bIsDoorOpen;
	void OpenCloseDoor();

	
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	
	
};
