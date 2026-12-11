
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PressureSwitch.generated.h"

class UBoxComponent;
class UStaticMeshComponent;
class UMaterialInterface;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FPressureSwitchEvent);

UCLASS()
class PORT20260510_API APressureSwitch : public AActor
{
    GENERATED_BODY()

public:
    APressureSwitch();

    virtual void Tick(float DeltaTime) override;

protected:

    virtual void BeginPlay() override;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Switch")
    UStaticMeshComponent* SwitchMesh;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Switch")
    UBoxComponent* TriggerBox;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Switch")
    bool bIsPressed = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Switch")
    UMaterialInterface* InactiveMaterial = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Switch")
    UMaterialInterface* ActiveMaterial = nullptr;

public:

    UPROPERTY(BlueprintAssignable, Category = "Switch")
    FPressureSwitchEvent OnSwitchPressed;

    UPROPERTY(BlueprintAssignable, Category = "Switch")
    FPressureSwitchEvent OnSwitchReleased;
};
