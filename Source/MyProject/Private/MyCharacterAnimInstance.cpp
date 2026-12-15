// Fill out your copyright notice in the Description page of Project Settings.


#include "MyCharacterAnimInstance.h"

#include "GameFramework/CharacterMovementComponent.h"
#include <MyCharacter.h>
#include "Camera/CameraComponent.h"

void UMyCharacterAnimInstance::NativeBeginPlay()
{
	Super::NativeBeginPlay();

	APawn* Pawn = TryGetPawnOwner();
	if (!IsValid(Pawn)) {
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("Anim Instance no ha conseguido cargar Pawn"));
		return;
	}

	CharacterMovementComponent = Pawn->GetComponentByClass<UCharacterMovementComponent>();
	MyCharacter = Cast<AMyCharacter>(Pawn);
	if (!IsValid(MyCharacter)) {
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("Anim Instance no ha conseguido cargar MyCharacter"));
		return;
	}
	// Cast<AMyCharacter>(TryGetPawnOwner());
}

void UMyCharacterAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);

	if (!IsValid(CharacterMovementComponent))
	{
		//GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("Anim Instance no ha conseguido cargar CharacterMovement"));
		return;
	}
	
	const FVector CharacterVelocity = CharacterMovementComponent->Velocity;
	VelocityCmasmas = CharacterVelocity.Size2D();
	IsMovingCmasmas = VelocityCmasmas > 0;
	ZVelocityCmasmas = CharacterVelocity.Z;
	IsFallingCmasmas = CharacterMovementComponent->IsFalling();

	if (IsValid(MyCharacter))
	{
		IsFiringCmasmas = MyCharacter->bIsFiring;
		HasDiedCmasCmas = MyCharacter->bIsDead;
		HasWonCmasCmas = MyCharacter->bHasWon;
		XRotatorCmasmas = - MyCharacter->GetPlayerCameraComponent()->GetComponentRotation().Pitch;
	}

}