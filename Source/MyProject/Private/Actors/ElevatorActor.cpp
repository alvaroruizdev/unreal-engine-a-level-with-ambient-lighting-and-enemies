


#include "Actors/ElevatorActor.h"


// Sets default values
AElevatorActor::AElevatorActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

    
}

// Called when the game starts or when spawned
void AElevatorActor::BeginPlay()
{
    Super::BeginPlay();

    StartPos = this->GetActorLocation();
}

// Called every frame
void AElevatorActor::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    // Evitamos divisiones por cero si por error configuran el tiempo a 0
    if (CycleTime <= 0.0f) return;

    // 1. Calculamos el progreso del ciclo usando el tiempo del mundo actual
    // Esto genera una onda que sube y baja de forma repetitiva
    float TimeSeconds = GetWorld()->GetTimeSeconds();

    // Frecuencia basada en el tiempo de ciclo
    float CyclesPerSecond = 1.0f / CycleTime;

    // Usamos seno para oscilar entre -1 y 1, y lo transformamos para que oscile entre 0 y 1
    float SineValue = FMath::Sin(TimeSeconds * CyclesPerSecond * 2.0f * PI);
    float Alpha = (SineValue + 1.0f) * 0.5f; // Alpha va de 0.0 (abajo) a 1.0 (arriba)

    // 2. Calculamos la altura actual interpolando linealmente entre la posición inicial y la altura máxima
    // (Asumiendo que guardaste tu posición inicial StartLocation en BeginPlay)
    float CurrentZOffset = Alpha * CycleLength;

    FVector NewLocation = StartPos;
    NewLocation.Z += CurrentZOffset;

    // 3. Aplicamos la nueva posición al actor
    SetActorLocation(NewLocation);
}


