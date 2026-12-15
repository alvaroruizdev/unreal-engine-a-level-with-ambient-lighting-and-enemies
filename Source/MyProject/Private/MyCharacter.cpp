


#include "MyCharacter.h"

// includes de las forward declarations
#include "Camera/CameraComponent.h"
#include "GameFrameWork/SpringArmComponent.h"


// Input system
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "Engine/LocalPlayer.h"
#include <GameFramework/InputSettings.h>
#include "Actors/ProjectileActor.h"
#include "Components/CapsuleComponent.h"
#include "Components/GunComponent.h"
#include "Interactuable.h"
#include "MyGameMode.h"

// Sets default values
AMyCharacter::AMyCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// Create spring arm
    SpringArmComponent = CreateDefaultSubobject<USpringArmComponent>("SpringArmComponent");
    SpringArmComponent->SetupAttachment(RootComponent);
    SpringArmComponent->TargetArmLength = 400.0f;
	SpringArmComponent->bUsePawnControlRotation = true;

	// Create camera
    CameraComponent = CreateDefaultSubobject<UCameraComponent>("CameraComponent");
    CameraComponent->SetupAttachment(SpringArmComponent);
	CameraComponent->bUsePawnControlRotation = false;

	// Create firescene
	FireSceneComponent = CreateDefaultSubobject<USceneComponent>("FireSceneComponent");
	FireSceneComponent->SetupAttachment(GetCapsuleComponent());

	// Create gun
	GunComponent = CreateDefaultSubobject<UGunComponent>("GunComponent");
	// GunComponent->SetupAttachment(RootComponent);
	GunComponent->SetupAttachment(GetMesh(), TEXT("RightHandSocket"));

}

// Posicionar gun en la mano derecha
void AMyCharacter::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);

	if (GunComponent && GetMesh())
	{
		GunComponent->AttachToComponent(
			GetMesh(),
			FAttachmentTransformRules::SnapToTargetNotIncludingScale,
			TEXT("RightHandSocket")
		);
	}
}

// Called when the game starts or when spawned
void AMyCharacter::BeginPlay()
{
	Super::BeginPlay();
	bIsFiring = false;
	bHasWon = false;
	bIsDead = false;

	// Añadir controller
	APlayerController* PlayerController =
		Cast<APlayerController>(Controller);
	if (!IsValid(PlayerController)) {
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("PlayerController invalido"));
		return;
	}
	else {
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, TEXT("PlayerController ok"));
	}

	// Añadir Input System
	UEnhancedInputLocalPlayerSubsystem* Subsystem =
		ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem
		>(PlayerController->GetLocalPlayer());
	if (!IsValid(Subsystem)) {
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("Input subsystem invalido"));
		return;
	}

	if (!DefaultMappingContext)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("DefaultMappingContext es NULL!"));
		return;
	}

	Subsystem->AddMappingContext(DefaultMappingContext, 0);
	GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, TEXT("Begin play ok"));
	
}



// Called every frame
void AMyCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void AMyCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);


	UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	if (!IsValid(EnhancedInputComponent)) {
		GEngine->AddOnScreenDebugMessage(-1, 20.f, FColor::Red, TEXT("Enhanced input component es null"));
		return;
	}

	if (!MoveAction || !LookAction || !JumpAction || !ShootAction || !InteractionAction)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("Alguna de las input actions del character es null"));
		UE_LOG(LogTemp, Error, TEXT("Some action (move, look, jump) is NULL"));
		return;
	}

	EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AMyCharacter::Move);
	EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AMyCharacter::Look);
	EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
	EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);
	EnhancedInputComponent->BindAction(InteractionAction, ETriggerEvent::Started, this, &AMyCharacter::Interact);

	// Vinculamos el disparo (Started se ejecuta solo al presionar la tecla/botón una vez)
	EnhancedInputComponent->BindAction(ShootAction, ETriggerEvent::Started, this, &AMyCharacter::Shoot);
	EnhancedInputComponent->BindAction(ShootAction, ETriggerEvent::Completed, this, &AMyCharacter::StopShooting);

	GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, TEXT("SetupInputAction ok"));
}

void AMyCharacter::GetShot()
{
	GEngine->AddOnScreenDebugMessage(-1, 1.f, FColor::Orange, TEXT("Player Get shot!"));
	if (AMyGameMode* GM = GetWorld()->GetAuthGameMode<AMyGameMode>())
	{
		bIsDead = true;
		if (APlayerController* PC = Cast<APlayerController>(GetController()))
		{
			DisableInput(PC);
		}
		GM->HandlePlayerDied();
	}
	else {
		GEngine->AddOnScreenDebugMessage(-1, 1.f, FColor::Red, TEXT("My Game mode not found"));
	}
}

void AMyCharacter::Look(const FInputActionValue& InputActionValue) {
	FVector2D LookVector = InputActionValue.Get<FVector2D>();
	AddControllerYawInput(LookVector.X);
	AddControllerPitchInput(LookVector.Y);
}

void AMyCharacter::Move(const FInputActionValue& InputActionValue)
{

	FVector2d MovementVector = InputActionValue.Get<FVector2D>();
	if (!IsValid(Controller)) {
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("Controller es null"));
		return;
	}
	const FRotator Rotation = Controller->GetControlRotation();
	const FRotator YawRotation = FRotator(0.0f, Rotation.Yaw, 0.0f);
	const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);
	AddMovementInput(ForwardDirection, MovementVector.Y);
	AddMovementInput(RightDirection, MovementVector.X);

}

void AMyCharacter::Interact()
{

	GEngine->AddOnScreenDebugMessage(-1, 1.f, FColor::Orange, TEXT("Interact pressed"));

	FVector StartLocation;
	FRotator Rotation;
	GetActorEyesViewPoint(StartLocation, Rotation);
	FVector EndLocation = StartLocation + (Rotation.Vector() * 200.0f);
	FHitResult HitResult;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);
	DrawDebugLine(GetWorld(), StartLocation, EndLocation, FColor::Yellow, false, 5.0f);
	bool BHit = GetWorld()->LineTraceSingleByChannel(HitResult, StartLocation, EndLocation, ECC_Visibility, Params);
	if (BHit)
	{
		AActor* HitActor = HitResult.GetActor();
		if (!IsValid(HitActor)) return;
		if (HitActor->GetClass()->ImplementsInterface(UInteractuable::StaticClass()))
		{
			IInteractuable::Execute_Interact(HitActor, this);
		}
	}
}


void AMyCharacter::Shoot()
{
	// Mensaje temporal de depuración para confirmar el disparo
	// GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Orange, TEXT("Shoot!"));
	UE_LOG(LogTemp, Warning, TEXT("Disparo ejecutado"));

	GunComponent->Fire(FireSceneComponent);

	bIsFiring = true;

	//FVector SpawnPos = FireSceneComponent->GetComponentLocation();
	//FRotator SpawnRot = FireSceneComponent->GetComponentRotation();
	//FActorSpawnParameters SpawnInfo;
	//SpawnInfo.Owner = this;
	//GetWorld()->SpawnActor<AProjectileActor>(ProjectileActorClass, SpawnPos, SpawnRot, SpawnInfo);
	
}

void AMyCharacter::StopShooting()
{
	// GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Yellow, TEXT("Stop shooting"));
	bIsFiring = false;
}

// Fix for InputComponent

UInputComponent* AMyCharacter::CreatePlayerInputComponent()
{
	// return Super::CreatePlayerInputComponent(); // OJALA, PERO NO.
	static const FName InputComponentName(TEXT("PawnInputComponent0"));
	return NewObject<UEnhancedInputComponent>(this, UEnhancedInputComponent::StaticClass(), InputComponentName);
}


