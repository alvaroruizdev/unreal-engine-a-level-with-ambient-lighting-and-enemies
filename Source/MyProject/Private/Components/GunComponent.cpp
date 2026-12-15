// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/GunComponent.h"
#include "Actors/BasicActor.h"

UGunComponent::UGunComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void UGunComponent::Fire(USceneComponent* FirePosComponent)
{
	FHitResult OutHit;

	FVector StartPos = FirePosComponent->GetComponentLocation();
	FVector EndPos = StartPos + FirePosComponent->GetForwardVector() * Distance;

	FCollisionQueryParams CollisionQueryParams; // Filtros de colision, opciones para ignorar (vacío)

	DrawDebugLine(GetWorld(), StartPos, EndPos, FColor::Red, false, 1);
	


	if (GetWorld()->LineTraceSingleByChannel(OutHit, StartPos, EndPos, ECC_Visibility, CollisionQueryParams))
	{
		if (OutHit.bBlockingHit) // COnfirma impacto válido
		{
			AActor* HitActor = OutHit.GetActor();
			if (IsValid(HitActor))
			{
				// Intentamos convertir el actor impactado a tu clase ABasicActor
				ABasicActor* BasicActor = Cast<ABasicActor>(HitActor);

				if (BasicActor)
				{
					BasicActor->GetHit();
					GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Orange, FString::Printf(TEXT("Basic shootable Disparado: %s"), *BasicActor->GetName()));
				}
				else
				{
					// Si es otro tipo de actor normal
					GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::Yellow, FString::Printf(TEXT("Hitting Actor: %s"), *HitActor->GetName()));
				}

				/*GEngine->AddOnScreenDebugMessage(-1, 10.0f, FColor::Orange, FString::Printf(TEXT("Hitting Actor: %s, Impact Point: %s, Impact Normal: %s"),
					*OutHit.GetActor()->GetName(),
					*OutHit.ImpactPoint.ToString(),
					*OutHit.ImpactNormal.ToString()
				));*/

			}

		}
	}

	// Particles
	FRotator ExplosionRotation = FirePosComponent->GetComponentRotation();
	GetWorld()->SpawnActor<AActor>(ExplosionEffect, StartPos, ExplosionRotation);

}