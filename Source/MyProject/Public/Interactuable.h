

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "Interactuable.generated.h"

UINTERFACE(MinimalAPI, Blueprintable)
class UInteractuable : public UInterface
{
    GENERATED_BODY()
};

class MYPROJECT_API IInteractuable
{
    GENERATED_BODY()

public:
    // La función que pide tu tutorial
    UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Interaction")
    void Interact(AActor* Interactor);
};