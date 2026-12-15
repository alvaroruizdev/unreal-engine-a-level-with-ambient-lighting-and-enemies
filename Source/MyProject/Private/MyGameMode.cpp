


#include "MyGameMode.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"
#include "Engine/World.h"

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

void AMyGameMode::HandlePlayerDied()
{
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, TimeToRestart, FColor::Red, TEXT("Has muerto. Reiniciando nivel..."));
	}

	if (UWorld* World = GetWorld())
	{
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
}

void AMyGameMode::TriggerVictory(const FText& VictoryMessage)
{
	OnGameVictory(VictoryMessage);
}

void AMyGameMode::RestartCurrentLevel()
{
	if (UWorld* World = GetWorld())
	{
		const FName CurrentLevelName(*UGameplayStatics::GetCurrentLevelName(World, true));
		UGameplayStatics::OpenLevel(World, CurrentLevelName);
	}
}



