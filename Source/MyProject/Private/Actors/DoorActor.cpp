


#include "Actors/DoorActor.h"


// Sets default values
ADoorActor::ADoorActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

void ADoorActor::Interact_Implementation(AActor* Interactor)
{
	bIsDoorOpen = !bIsDoorOpen;
	OpenCloseDoor();
}

void ADoorActor::OpenCloseDoor()
{
	TargetPosition = GetActorLocation() + DoorMovementOffset * ((bIsDoorOpen) ? -1 : 1);
	// SetActorLocation(TargetPosition);
}

void ADoorActor::BeginPlay()
{
	Super::BeginPlay();
	TargetPosition = GetActorLocation();
}



// Called when the game starts or when spawned
//void ADoorActor::BeginPlay()
//{
//	Super::BeginPlay();
//	
//}

// Called every frame
void ADoorActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	FVector CurrentLocation = GetActorLocation();
	FVector NewLocation = FMath::VInterpTo(CurrentLocation, TargetPosition, DeltaTime, doorSpeed);

	SetActorLocation(NewLocation);
}


