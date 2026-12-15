


#include "MyGameMode.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"
#include "Engine/World.h"
#include "MyCharacter.h"

AMyGameMode::AMyGameMode()
{
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnClass(TEXT("/Game/Blueprints/BP_Character"));
	if (PlayerPawnClass.Class != NULL)
	{
		DefaultPawnClass = PlayerPawnClass.Class;
	}
	else {
		if (GEngine)
			GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Yellow, TEXT("NO CARGA BP_CHAR"));
	}

}

void AMyGameMode::RestartAfterSomeTime() {
	UWorld* World = GetWorld();
	if (!IsValid(World))
	{
		return;
	}

	// Si el timer ya está contando, no lo reiniciamos
	if (World->GetTimerManager().IsTimerActive(RestartTimerHandle))
	{
		return;
	}
	if (TimeToRestart <= 0.0f)
	{
		RestartCurrentLevel();
		return;
	}
	World->GetTimerManager().SetTimer(
		RestartTimerHandle,
		this,
		&AMyGameMode::RestartCurrentLevel,
		TimeToRestart,
		false
	);
}
void AMyGameMode::HandlePlayerDied()
{
	if (GEngine)
		GEngine->AddOnScreenDebugMessage(-1, TimeToRestart, FColor::Red, TEXT("Has muerto. Reiniciando nivel..."));

	RestartAfterSomeTime();

}

void AMyGameMode::TriggerVictory(const FText& VictoryMessage)
{
	if (AMyCharacter* MyCharacter = Cast<AMyCharacter>(UGameplayStatics::GetPlayerPawn(this, 0)))
	{
		// Si ya está muerto, no puede ganar
		if (MyCharacter->bIsDead)
		{
			return;
		}

		MyCharacter->bHasWon = true;
		if (APlayerController* PC = Cast<APlayerController>(MyCharacter->GetController()))
		{
			MyCharacter->DisableInput(PC);
		}

	}

	if (GEngine)
		GEngine->AddOnScreenDebugMessage(-1, TimeToRestart, FColor::Magenta, TEXT("Ganó!! Reiniciando nivel..."));
	OnGameVictory(VictoryMessage);
	RestartAfterSomeTime();
}

void AMyGameMode::RestartCurrentLevel()
{

	if (UWorld* World = GetWorld())
	{
		const FName CurrentLevelName(*UGameplayStatics::GetCurrentLevelName(World, true));
		UGameplayStatics::OpenLevel(World, CurrentLevelName);
	}
}



