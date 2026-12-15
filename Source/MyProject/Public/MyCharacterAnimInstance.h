// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "MyCharacterAnimInstance.generated.h"

/**
 * 
 */

class UCharacterMovementComponent;
class AMyCharacter;

UCLASS()
class MYPROJECT_API UMyCharacterAnimInstance : public UAnimInstance
{
	GENERATED_BODY()

protected:
	UPROPERTY();
	UCharacterMovementComponent* CharacterMovementComponent;

	UPROPERTY();
	AMyCharacter* MyCharacter;

	UPROPERTY(BlueprintReadOnly);
	bool IsMovingCmasmas = false;

	UPROPERTY(BlueprintReadOnly);
	bool IsFallingCmasmas = false;

	UPROPERTY(BlueprintReadOnly);
	float VelocityCmasmas;

	UPROPERTY(BlueprintReadOnly);
	float ZVelocityCmasmas;

	UPROPERTY(BlueprintReadOnly);
	bool IsFiringCmasmas = false;

	UPROPERTY(BlueprintReadOnly);
	bool HasDiedCmasCmas = false;

	UPROPERTY(BlueprintReadOnly);
	bool HasWonCmasCmas = false;

	UPROPERTY(BlueprintReadOnly);
	float XRotatorCmasmas = 0;

public:
	virtual void NativeUpdateAnimation(float DeltaSeconds) override;
	virtual void NativeBeginPlay() override;
	
};
