


#include "Actors/BasicActor.h"


// Sets default values
ABasicActor::ABasicActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

void ABasicActor::GetHit()
{
	life -= lifePerHit;

	timeSinceLastHit = 0.0f;
	SetMatToRed();

	if (life <= 0) {
		Destroy();
	}
}

// Called when the game starts or when spawned
void ABasicActor::BeginPlay()
{
	Super::BeginPlay();
    MeshComp = FindComponentByClass<UStaticMeshComponent>();

}

// Called every frame
void ABasicActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
    if (timeSinceLastHit < timeInHitState)
    {
        timeSinceLastHit += DeltaTime;

        // Si ya ha pasado el tiempo establecido, devolvemos el material a la normalidad
        if (timeSinceLastHit >= timeInHitState)
        {
            ResetMat();
        }
    }
}

void ABasicActor::SetMatToRed()
{
    if (MeshComp)
    {
        UMaterialInstanceDynamic* DynMat = MeshComp->CreateAndSetMaterialInstanceDynamic(0);
        if (DynMat)
        {
            DynMat->SetVectorParameterValue(TEXT("Color"), FLinearColor::Red);
        }
    }
}

void ABasicActor::ResetMat()
{
    if (MeshComp)
    {
        UMaterialInstanceDynamic* DynMat = MeshComp->CreateAndSetMaterialInstanceDynamic(0);
        if (DynMat)
        {
            // Vuelve al blanco o al color original que prefieras
            DynMat->SetVectorParameterValue(TEXT("Color"), FLinearColor::White);
        }
    }
}


