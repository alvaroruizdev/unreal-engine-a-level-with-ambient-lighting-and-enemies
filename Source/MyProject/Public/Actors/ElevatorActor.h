

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ElevatorActor.generated.h"

UCLASS()
class MYPROJECT_API AElevatorActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AElevatorActor();

protected:

	// Tiempo que tarda en completarse un ciclo
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ElevatorSettings")
	float CycleTime = 4.0f;

	// Distancia total de desplazamiento vertical
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ElevatorSettings")
	float CycleLength = 500.0f;

	FVector StartPos;
	// Called when the game starts or when spawned

public:	
	void BeginPlay();

	// Called every frame
	virtual void Tick(float DeltaTime) override;

	
	
};
