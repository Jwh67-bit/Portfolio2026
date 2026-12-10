
// Copyright Epic Games, Inc. All Rights Reserved.

#include "port20260510Character.h"
#include "Animation/AnimInstance.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "EnhancedInputComponent.h"
#include "InputActionValue.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "port20260510.h"
#include "PhysicsEngine/PhysicsHandleComponent.h"
#include "Components/PrimitiveComponent.h"
#include "Components/InputComponent.h"
#include "InputCoreTypes.h"
#include "Engine/World.h"

Aport20260510Character::Aport20260510Character()
{
    GetCapsuleComponent()->InitCapsuleSize(55.f, 96.0f);

    FirstPersonMesh = CreateDefaultSubobject<USkeletalMeshComponent>(
        TEXT("First Person Mesh"));

    FirstPersonMesh->SetupAttachment(GetMesh());
    FirstPersonMesh->SetOnlyOwnerSee(true);
    FirstPersonMesh->FirstPersonPrimitiveType = EFirstPersonPrimitiveType::FirstPerson;
    FirstPersonMesh->SetCollisionProfileName(FName("NoCollision"));

    FirstPersonCameraComponent = CreateDefaultSubobject<UCameraComponent>(
        TEXT("First Person Camera"));

    FirstPersonCameraComponent->SetupAttachment(
        FirstPersonMesh, FName("head"));

    FirstPersonCameraComponent->SetRelativeLocationAndRotation(
        FVector(-2.8f, 5.89f, 0.0f),
        FRotator(0.0f, 90.0f, -90.0f));

    FirstPersonCameraComponent->bUsePawnControlRotation = true;
    FirstPersonCameraComponent->bEnableFirstPersonFieldOfView = true;
    FirstPersonCameraComponent->bEnableFirstPersonScale = true;
    FirstPersonCameraComponent->FirstPersonFieldOfView = 70.0f;
    FirstPersonCameraComponent->FirstPersonScale = 0.6f;

    GetMesh()->SetOwnerNoSee(true);
    GetMesh()->FirstPersonPrimitiveType = EFirstPersonPrimitiveType::WorldSpaceRepresentation;

    GetCapsuleComponent()->SetCapsuleSize(34.0f, 96.0f);

    GetCharacterMovement()->BrakingDecelerationFalling = 1500.0f;
    GetCharacterMovement()->AirControl = 0.5f;

    // P6 - Physics Handle
    PrimaryActorTick.bCanEverTick = true;

    PhysicsHandle = CreateDefaultSubobject<UPhysicsHandleComponent>(
        TEXT("PhysicsHandle"));
}

void Aport20260510Character::SetupPlayerInputComponent(
    UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    // P6 - Pick up and release objects
    PlayerInputComponent->BindKey(
        EKeys::LeftMouseButton,
        IE_Pressed,
        this,
        &Aport20260510Character::ToggleGrab
    );
    PlayerInputComponent->BindKey(
        EKeys::RightMouseButton,
        IE_Pressed,
        this,
        &Aport20260510Character::ThrowObject
    );
    if (UEnhancedInputComponent* EnhancedInputComponent =
        Cast<UEnhancedInputComponent>(PlayerInputComponent))
    {
        // Jumping
        EnhancedInputComponent->BindAction(
            JumpAction, ETriggerEvent::Started,
            this, &Aport20260510Character::DoJumpStart);

        EnhancedInputComponent->BindAction(
            JumpAction, ETriggerEvent::Completed,
            this, &Aport20260510Character::DoJumpEnd);

        // Moving
        EnhancedInputComponent->BindAction(
            MoveAction, ETriggerEvent::Triggered,
            this, &Aport20260510Character::MoveInput);

        // Looking
        EnhancedInputComponent->BindAction(
            LookAction, ETriggerEvent::Triggered,
            this, &Aport20260510Character::LookInput);

        EnhancedInputComponent->BindAction(
            MouseLookAction, ETriggerEvent::Triggered,
            this, &Aport20260510Character::LookInput);
    }
    else
    {
        UE_LOG(Logport20260510, Error,
            TEXT("Failed to find Enhanced Input Component!"));
    }
}

void Aport20260510Character::MoveInput(
    const FInputActionValue& Value)
{
    FVector2D MovementVector = Value.Get<FVector2D>();

    DoMove(MovementVector.X, MovementVector.Y);
}

void Aport20260510Character::LookInput(
    const FInputActionValue& Value)
{
    FVector2D LookAxisVector = Value.Get<FVector2D>();

    DoAim(LookAxisVector.X, LookAxisVector.Y);
}

void Aport20260510Character::DoAim(float Yaw, float Pitch)
{
    if (GetController())
    {
        AddControllerYawInput(Yaw);
        AddControllerPitchInput(Pitch);
    }
}

void Aport20260510Character::DoMove(float Right, float Forward)
{
    if (GetController())
    {
        AddMovementInput(GetActorRightVector(), Right);
        AddMovementInput(GetActorForwardVector(), Forward);
    }
}

void Aport20260510Character::DoJumpStart()
{
    Jump();
}

void Aport20260510Character::DoJumpEnd()
{
    StopJumping();
}

// P6 - Pick up or release a physics object
void Aport20260510Character::ToggleGrab()
{
    UE_LOG(LogTemp, Warning, TEXT("Left click detected!"));

    if (!PhysicsHandle || !FirstPersonCameraComponent)
    {
        return;
    }

    // Release the object if already holding one
    if (PhysicsHandle->GetGrabbedComponent())
    {
        PhysicsHandle->ReleaseComponent();

        UE_LOG(LogTemp, Warning, TEXT("Object released!"));
        return;
    }

    // Line trace from the first person camera
    FVector Start =
        FirstPersonCameraComponent->GetComponentLocation();

    FVector End = Start +
        FirstPersonCameraComponent->GetForwardVector()
        * GrabDistance;

    FHitResult Hit;

    FCollisionQueryParams Params;
    Params.AddIgnoredActor(this);

    bool bHit = GetWorld()->LineTraceSingleByChannel(
        Hit,
        Start,
        End,
        ECC_Visibility,
        Params
    );

    UE_LOG(LogTemp, Warning, TEXT("LineTrace hit: %s"),
        bHit ? TEXT("YES") : TEXT("NO"));

    if (bHit)
    {
        UE_LOG(LogTemp, Warning, TEXT("Hit Actor: %s"),
            *GetNameSafe(Hit.GetActor()));

        UPrimitiveComponent* HitComponent = Hit.GetComponent();

        UE_LOG(LogTemp, Warning, TEXT("Simulating Physics: %s"),
            (HitComponent && HitComponent->IsSimulatingPhysics())
            ? TEXT("YES") : TEXT("NO"));

        // Grab the physics object
        if (HitComponent && HitComponent->IsSimulatingPhysics())
        {
            PhysicsHandle->GrabComponentAtLocationWithRotation(
                HitComponent,
                NAME_None,
                HitComponent->GetComponentLocation(),
                HitComponent->GetComponentRotation()
            );

            UE_LOG(LogTemp, Warning, TEXT("Object grabbed!"));
        }
    }
}


// P6 - Update the held object's position and rotation
void Aport20260510Character::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (PhysicsHandle &&
        PhysicsHandle->GetGrabbedComponent() &&
        FirstPersonCameraComponent)
    {
        FVector TargetLocation =
            FirstPersonCameraComponent->GetComponentLocation() +
            FirstPersonCameraComponent->GetForwardVector()
            * HoldDistance;

        FRotator TargetRotation =
            FirstPersonCameraComponent->GetComponentRotation();

        PhysicsHandle->SetTargetLocationAndRotation(
            TargetLocation,
            TargetRotation
        );
    }
}

// P6 - Throw the held object
void Aport20260510Character::ThrowObject()
{
    if (!PhysicsHandle || !FirstPersonCameraComponent)
    {
        return;
    }

    UPrimitiveComponent* HeldComponent =
        PhysicsHandle->GetGrabbedComponent();

    if (!HeldComponent)
    {
        return;
    }

    PhysicsHandle->ReleaseComponent();

    FVector ThrowDirection =
        FirstPersonCameraComponent->GetForwardVector();

    HeldComponent->WakeAllRigidBodies();

    HeldComponent->AddImpulse(
        ThrowDirection * ThrowStrength,
        NAME_None,
        true
    );

    UE_LOG(LogTemp, Warning, TEXT("Object thrown!"));
}



