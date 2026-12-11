
#include "PressureSwitch.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/Character.h"
#include "UObject/ConstructorHelpers.h"
#include "Materials/MaterialInterface.h"

APressureSwitch::APressureSwitch()
{
    PrimaryActorTick.bCanEverTick = true;

    SwitchMesh = CreateDefaultSubobject<UStaticMeshComponent>(
        TEXT("SwitchMesh"));

    RootComponent = SwitchMesh;

    static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(
        TEXT("/Engine/BasicShapes/Cube.Cube"));

    if (CubeMesh.Succeeded())
    {
        SwitchMesh->SetStaticMesh(CubeMesh.Object);
    }

    SwitchMesh->SetCollisionProfileName(TEXT("BlockAll"));

    TriggerBox = CreateDefaultSubobject<UBoxComponent>(
        TEXT("TriggerBox"));

    TriggerBox->SetupAttachment(SwitchMesh);

    TriggerBox->SetBoxExtent(FVector(50.0f, 50.0f, 15.0f));
    TriggerBox->SetRelativeLocation(FVector(0.0f, 0.0f, 20.0f));

    TriggerBox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    TriggerBox->SetCollisionResponseToAllChannels(ECR_Ignore);

    TriggerBox->SetCollisionResponseToChannel(
        ECC_Pawn, ECR_Overlap);

    TriggerBox->SetCollisionResponseToChannel(
        ECC_PhysicsBody, ECR_Overlap);

    TriggerBox->SetCollisionResponseToChannel(
        ECC_WorldDynamic, ECR_Overlap);

    TriggerBox->SetGenerateOverlapEvents(true);
}

void APressureSwitch::BeginPlay()
{
    Super::BeginPlay();

    if (InactiveMaterial)
    {
        SwitchMesh->SetMaterial(0, InactiveMaterial);
    }
}

void APressureSwitch::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    TArray<UPrimitiveComponent*> OverlappingComponents;
    TriggerBox->GetOverlappingComponents(OverlappingComponents);

    bool bShouldBePressed = false;

    for (UPrimitiveComponent* Component : OverlappingComponents)
    {
        if (!Component || Component->GetOwner() == this)
        {
            continue;
        }

        if (Cast<ACharacter>(Component->GetOwner()))
        {
            bShouldBePressed = true;
            break;
        }

        if (Component->IsSimulatingPhysics())
        {
            bShouldBePressed = true;
            break;
        }
    }

    if (bShouldBePressed != bIsPressed)
    {
        bIsPressed = bShouldBePressed;

        if (bIsPressed)
        {
            if (ActiveMaterial)
            {
                SwitchMesh->SetMaterial(0, ActiveMaterial);
            }

            UE_LOG(LogTemp, Warning,
                TEXT("Pressure switch activated!"));

            OnSwitchPressed.Broadcast();
        }
        else
        {
            if (InactiveMaterial)
            {
                SwitchMesh->SetMaterial(0, InactiveMaterial);
            }

            UE_LOG(LogTemp, Warning,
                TEXT("Pressure switch released!"));

            OnSwitchReleased.Broadcast();
        }
    }
}
