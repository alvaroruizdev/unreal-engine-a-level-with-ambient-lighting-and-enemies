


#include "Actors/BasicActor.h"

int ABasicActor::RemainingCans = 4;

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





// EASTER EGG

void ShowEasterEggLog()
{

    const FString AsciiEaster = TEXT(
        "\n"
        "  #######          #             #####     #######  #######   ######\n"
        "  #                       #  #        #            #          #          #                  #            #\n"
        "  #                    #        #     #                         #          #                 #            #\n"
        "  #####        #            #     #####             #          #####       ######\n"
        "  #                  #######                 #          #          #                  #       #\n"
        "  #                  #            #   #            #          #          #                  #          #\n"
        "  #######   #            #     #####             #          #######  #             #\n"
    );

    const FString AsciiEgg = TEXT(
        "\n"
        "#######     #####       #####\n"
        "#                 #             #  #             #\n"
        "#                 #                  #\n"
        "#####       #     ####   #     ####\n"
        "#                 #             #  #             #\n"
        "#                 #             #  #             #\n"
        "#######     #####       #####\n"
    );


    // 1. Sale en Output Log (alineado con fuente monoespaciada)
    // UE_LOG(LogTemp, Display, TEXT("%s"), *AsciiArt);

    // 2. Sale en pantalla en una sola llamada
    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(
            -1,
            6.0f,
            FColor::Purple,
            AsciiEgg
        );
        GEngine->AddOnScreenDebugMessage(
            -1,
            6.0f,
            FColor::Purple,
            AsciiEaster
        );
    }
}

// Called when the game starts or when spawned
void ABasicActor::BeginPlay()
{
    Super::BeginPlay();
    RemainingCans = TOTAL_CANS;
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

void ABasicActor::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    Super::EndPlay(EndPlayReason);

    if (EndPlayReason == EEndPlayReason::Destroyed)
    {
        RemainingCans--;

        if (RemainingCans <= 0)
        {
            ShowEasterEggLog();
        }
    }
}







