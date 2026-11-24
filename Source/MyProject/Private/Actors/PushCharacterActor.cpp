

#include "Actors/PushCharacterActor.h"
#include "MyCharacter.h"
#include "Components/BoxComponent.h"

// Sets default values
APushCharacterActor::APushCharacterActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	// PrimaryActorTick.bCanEverTick = true;

	BoxComponent = CreateDefaultSubobject<UBoxComponent>("Box Component");
	RootComponent = BoxComponent;
	BoxComponent->SetCollisionResponseToAllChannels(ECR_Ignore);		// Ignorar todos los canales
	BoxComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap); // Excepto el canal ECC_Pawn, que será overlap


	// Set callbacks
	BoxComponent->OnComponentBeginOverlap.AddUniqueDynamic(this, &APushCharacterActor::BeginOverlap);
	BoxComponent->OnComponentEndOverlap.AddUniqueDynamic(this, &APushCharacterActor::EndOverlap);
}

void APushCharacterActor::BeginOverlap(UPrimitiveComponent* OverLappepComponent, AActor* OtherActor, UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResults)
{
	GEngine->AddOnScreenDebugMessage(-1, 10.0f, FColor::Green, TEXT("HA ENTRADO UN ACTOR. Debería ser Pawn por restricciones de channel"));
	ACharacter* Character = Cast<ACharacter>(OtherActor);
	if (!IsValid(Character))
	{
		GEngine->AddOnScreenDebugMessage(-1, 10.0f, FColor::Red, TEXT("Character not valid :("));
		return;
	}
	Character->LaunchCharacter(-OtherActor->GetActorForwardVector() * ForzeImpulse, true, false);
}

void APushCharacterActor::EndOverlap(UPrimitiveComponent* OverLappepComponent, AActor* OtherActor, UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex)
{
	GEngine->AddOnScreenDebugMessage(-1, 10.0f, FColor::Magenta, TEXT("HA SALIDO UN PAWN"));
}

// Called when the game starts or when spawned
void APushCharacterActor::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
//void APushCharacterActor::Tick(float DeltaTime)
//{
//	Super::Tick(DeltaTime);
//
//}


