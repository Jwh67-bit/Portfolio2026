
#include "MultiSwitchController.h"

AMultiSwitchController::AMultiSwitchController()
{
    PrimaryActorTick.bCanEverTick = false;
}

void AMultiSwitchController::BeginPlay()
{
    Super::BeginPlay();
}

void AMultiSwitchController::ActivateSwitch(int32 SwitchIndex)
{
    if (SwitchIndex == 1)
    {
        bSwitch1Activated = true;
        UE_LOG(LogTemp, Warning, TEXT("Switch 1 activated!"));
    }
    else if (SwitchIndex == 2)
    {
        bSwitch2Activated = true;
        UE_LOG(LogTemp, Warning, TEXT("Switch 2 activated!"));
    }

    if (bSwitch1Activated && bSwitch2Activated && !bDoorOpened)
    {
        bDoorOpened = true;
        UE_LOG(LogTemp, Warning, TEXT("Both switches activated!"));

        OnAllSwitchesActivated.Broadcast();
    }
}
