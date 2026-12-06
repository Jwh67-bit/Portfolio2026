
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MultiSwitchController.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnAllSwitchesActivated);
UCLASS()
class PORT20260510_API AMultiSwitchController : public AActor
{
    GENERATED_BODY()

public:
    AMultiSwitchController();

    UFUNCTION(BlueprintCallable, Category = "Switch")
    void ActivateSwitch(int32 SwitchIndex);

    UPROPERTY(BlueprintAssignable, Category = "Switch")
    FOnAllSwitchesActivated OnAllSwitchesActivated;

protected:
    virtual void BeginPlay() override;

private:
    bool bSwitch1Activated = false;
    bool bSwitch2Activated = false;
    bool bDoorOpened = false;
};
