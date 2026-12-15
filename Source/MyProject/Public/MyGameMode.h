

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "MyGameMode.generated.h"

/**
 * 
 */



UCLASS()
class MYPROJECT_API AMyGameMode : public AGameModeBase
{
	GENERATED_BODY()
	
public:
	AMyGameMode();

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "GameFlow", meta = (ClampMin = "0.0"))
	float TimeToRestart = 1.5f;

	UFUNCTION(BlueprintCallable, Category = "GameFlow")
	void HandlePlayerDied();

	UFUNCTION(BlueprintCallable, Category = "GameFlow")
	void TriggerVictory(const FText& VictoryMessage);

	// Implementable en tu BP hijo del GameMode para mostrar un Widget o texto chulo
	UFUNCTION(BlueprintImplementableEvent, Category = "GameFlow")
	void OnGameVictory(const FText& VictoryMessage);

	UFUNCTION(BlueprintCallable, Category = "GameFlow")
	void RestartCurrentLevel();

private:
	FTimerHandle RestartTimerHandle;

	
};
