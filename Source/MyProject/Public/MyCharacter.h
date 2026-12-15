

#pragma once

// ============= //
// TODO: HealthComponent, editar .cpp para delegar en GunComponent la creación del proyectil
// Parte 3: traytracing pag 18


#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "InputActionValue.h"

#include "MyCharacter.generated.h"

// Forward declaration
class USpringArmComponent;
class UCameraComponent;
class UInputMappingContext;
class UInputAction;
class USceneComponent;
class AProjectileActor;
class UHealthComponent;
class UGunComponent;


UCLASS()
class MYPROJECT_API AMyCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AMyCharacter();

	bool bIsFiring;
	bool bIsDead;
	bool bHasWon;

	UCameraComponent* GetPlayerCameraComponent() const
	{
		return CameraComponent;
	}

	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Para editar en el BP correctamente el guncomponent
	virtual void OnConstruction(const FTransform& Transform) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	void GetShot();

protected:

	//UPROPERTY(EditDefaultsOnly, Category = Components);
	//UHealthComponent* HealthComponent;

	UPROPERTY(EditDefaultsOnly, Category = Components);
	UGunComponent* GunComponent;

	UPROPERTY(EditDefaultsOnly, Category = Components)
	USpringArmComponent* SpringArmComponent;

	UPROPERTY(EditDefaultsOnly, Category = Components)
	UCameraComponent* CameraComponent;

	// Inputs

	UPROPERTY(EditDefaultsOnly, Category = Input)
	UInputMappingContext* DefaultMappingContext;

	UPROPERTY(EditDefaultsOnly, Category = Input)
	UInputAction* MoveAction;

	UPROPERTY(EditDefaultsOnly, Category = Input)
	UInputAction* LookAction;

	UPROPERTY(EditDefaultsOnly, Category = Input)
	UInputAction* JumpAction;

	UPROPERTY(EditDefaultsOnly, Category = Input);
	UInputAction* InteractionAction;

	// shoot
	UPROPERTY(EditDefaultsOnly, Category = Input)
	UInputAction* ShootAction;

	UPROPERTY(EditDefaultsOnly, Category = ProjectileConfig);
	TSubclassOf<AProjectileActor> ProjectileActorClass;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	USceneComponent* FireSceneComponent;


	void Interact();

	void Shoot();
	void StopShooting();


	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	void Move(const FInputActionValue& InputActionValue);
	void Look(const FInputActionValue& InputActionValue);
	// Jump function is already created in ACharacter class

	// Fix?
	virtual UInputComponent* CreatePlayerInputComponent() override;


	
};
