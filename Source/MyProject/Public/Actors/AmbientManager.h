#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "AmbientManager.generated.h"

class ADirectionalLight;
class AExponentialHeightFog;
class UNiagaraSystem;
class UNiagaraComponent;

UCLASS()
class MYPROJECT_API AAmbientManager : public AActor
{
	GENERATED_BODY()

public:
	AAmbientManager();

	virtual void Tick(float DeltaTime) override;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ambient")
	bool Enabled = true;
	// --- Referencias de escena ---
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ambient|DayCycle")
	TObjectPtr<ADirectionalLight> DirectionalLightActor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ambient|Fog")
	TObjectPtr<AExponentialHeightFog> HeightFogActor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ambient|Rain")
	TObjectPtr<UNiagaraSystem> RainSystemAsset;

	

	// --- Ciclo de día y sol ---
	// Duración total de un ciclo completo en segundos
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ambient|DayCycle", meta = (ClampMin = "1.0"))
	float DayLength = 120.0f;

	// Pitch mínimo al que baja el sol en la mitad del ciclo
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ambient|DayCycle")
	float MinPitch = -15.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ambient|DayCycle")
	float PitchPhaseOffset = -45.0f; // Para Yaw = 45 con cos(+1)

	// --- Niebla ---
	// Segundo dentro del ciclo en el que empieza a subir la niebla
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ambient|Fog", meta = (ClampMin = "0.0"))
	float StartsFogAt = 30.0f;

	// Segundo dentro del ciclo en el que empieza a bajar la niebla hacia su densidad inicial
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ambient|Fog", meta = (ClampMin = "0.0"))
	float StopFogAt = 60.0f;

	// Duración en segundos para pasar de densidad inicial a máxima
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ambient|Fog", meta = (ClampMin = "0.01"))
	float FogTransitionTime = 15.0f;

	// Densidad máxima de niebla a alcanzar
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ambient|Fog", meta = (ClampMin = "0.0"))
	float FogMaxDensity = 0.3f;

	// --- Lluvia --- //
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ambient|Rain")
	float RainZOffset = 300.0f;
	// Segundo dentro del ciclo en el que empieza a llover
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ambient|Rain", meta = (ClampMin = "0.0"))
	float StartsRainAt = 40.0f;

	// Segundo dentro del ciclo en el que deja de llover
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ambient|Rain", meta = (ClampMin = "0.0"))
	float StopRainingAt = 80.0f;

private:
	void ResolveSceneReferences();
	void UpdateSunCycle(float DeltaTime, float CycleAlpha);
	void EvaluateFogTrigger(float TimeInCycle);
	void BeginFogDensityTransition(float TargetDensity);
	void StepFogTransition();

	void SpawnRainOnPlayer();
	void DestroyActiveRain();
	void EvaluateRainWindow(float TimeInCycle);

	UPROPERTY()
	TObjectPtr<UNiagaraComponent> ActiveRainComponent;

	float ElapsedCycleTime = 0.0f;
	float InitialPitch = -45.0f;
	float InitialYaw = 0.0f;

	float InitialFogDensity = 0.0f;
	float FogStartDensity = 0.0f;
	float FogTargetDensity = 0.0f;
	float FogTransitionElapsed = 0.0f;
	bool bFogTriggeredThisCycle = false;
	bool bFogEndTriggeredThisCycle = false;

	FTimerHandle FogTimerHandle;
	static constexpr float FogTimerInterval = 0.02f;
};