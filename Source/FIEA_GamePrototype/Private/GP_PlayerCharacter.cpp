// Fill out your copyright notice in the Description page of Project Settings.

#include "GP_PlayerCharacter.h"
#include "GP_PlayerController.h"
#include "GP_SizeComponent.h"
#include "GP_SpecialActionComponent.h"
#include "GP_PickupComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Kismet/GameplayStatics.h"

AGP_PlayerCharacter::AGP_PlayerCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArm->SetupAttachment(GetRootComponent());
	SpringArm->TargetArmLength = DesiredArmLength;

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("MainCamera"));
	Camera->SetupAttachment(SpringArm, USpringArmComponent::SocketName);

	HoldPoint = CreateDefaultSubobject<USceneComponent>(TEXT("HoldPoint"));
	HoldPoint->SetupAttachment(GetRootComponent());
	HoldPoint->SetRelativeLocation(FVector(80.0f, 25.0f, 0.0f)); // For visually attaching the cube accurately. 
	HoldPoint->SetRelativeScale3D(FVector(0.6f));

	SizeComponent = CreateDefaultSubobject<UGP_SizeComponent>(TEXT("SizeComponent"));
	SpecialActionComponent = CreateDefaultSubobject<UGP_SpecialActionComponent>(TEXT("SpecialActionComponent"));
	PickupComponent = CreateDefaultSubobject<UGP_PickupComponent>(TEXT("PickupComponent"));
}

void AGP_PlayerCharacter::BeginPlay()
{
	Super::BeginPlay();

	AGP_PlayerController* PlayerController = Cast<AGP_PlayerController>(GetController());

	if (PlayerController)
	{
		if (auto* Sub = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			Sub->AddMappingContext(DefaultMappingContext, 0);
		}
	}

	GetCharacterMovement()->MaxWalkSpeed = BaseWalkSpeed;
}

void AGP_PlayerCharacter::Move(const FInputActionValue& Value)
{
	FVector2D MovementVector = Value.Get<FVector2D>();

	const FRotator YawRotation(0, GetControlRotation().Yaw, 0);

	const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

	AddMovementInput(ForwardDirection, MovementVector.Y);
	AddMovementInput(RightDirection, MovementVector.X);
}

void AGP_PlayerCharacter::Sprint(const FInputActionValue& Value)
{
	bool isSprinting = Value.Get<bool>();

	if (isSprinting)
	{
		GetCharacterMovement()->MaxWalkSpeed = BaseRunSpeed;
	}
	else
	{
		GetCharacterMovement()->MaxWalkSpeed = BaseWalkSpeed;
	}
}

void AGP_PlayerCharacter::Look(const FInputActionValue& Value)
{
	FVector2D RotationVector = Value.Get<FVector2D>();

	AddControllerYawInput(RotationVector.X);
	AddControllerPitchInput(RotationVector.Y);
}

void AGP_PlayerCharacter::Zoom(const FInputActionValue& Value)
{
	float ZoomValue = Value.Get<float>();
	DesiredArmLength = FMath::Clamp(DesiredArmLength + (ZoomValue * ZoomStep), MinimumArmLength, MaximumArmLength);
}

void AGP_PlayerCharacter::HandleJumpPressed()
{
	if (!GetCharacterMovement()->IsFalling())
	{
		Jump();
		UGameplayStatics::PlaySoundAtLocation(this, JumpSFX, GetActorLocation());
	}
	else if (!PickupComponent->IsHoldingCube)
	{
		SpecialActionComponent->CheckSpecialActionAvailability(SizeComponent->GetCurrentSize());
	}
}

void AGP_PlayerCharacter::Landed(const FHitResult& Hit)
{
	Super::Landed(Hit);
	SpecialActionComponent->OnLanded(Hit);
}

void AGP_PlayerCharacter::HandleJumpReleased()
{
	StopJumping();
	SpecialActionComponent->OnJumpReleased();
}

void AGP_PlayerCharacter::HandleGrow()
{
	SizeComponent->Grow();
}

void AGP_PlayerCharacter::HandleShrink()
{
	SizeComponent->Shrink();
}

void AGP_PlayerCharacter::HandleGrabOrDrop()
{
	if (SizeComponent->IsComponentTickEnabled())
	{
		return; // SizeComponent's tick is only enabled while changing sizes.
	}

	PickupComponent->GrabOrDrop();
}

void AGP_PlayerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	SpringArm->TargetArmLength = FMath::FInterpTo(SpringArm->TargetArmLength, DesiredArmLength, DeltaTime, ZoomInterpSpeed);
}

void AGP_PlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EIComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		EIComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AGP_PlayerCharacter::Move);
		EIComponent->BindAction(SprintAction, ETriggerEvent::Started, this, &AGP_PlayerCharacter::Sprint);
		EIComponent->BindAction(SprintAction, ETriggerEvent::Completed, this, &AGP_PlayerCharacter::Sprint);
		EIComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AGP_PlayerCharacter::Look);
		EIComponent->BindAction(ZoomAction, ETriggerEvent::Triggered, this, &AGP_PlayerCharacter::Zoom);

		EIComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &AGP_PlayerCharacter::HandleJumpPressed);
		EIComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &AGP_PlayerCharacter::HandleJumpReleased);

		EIComponent->BindAction(GrowAction, ETriggerEvent::Started, this, &AGP_PlayerCharacter::HandleGrow);
		EIComponent->BindAction(ShrinkAction, ETriggerEvent::Started, this, &AGP_PlayerCharacter::HandleShrink);

		EIComponent->BindAction(ToggleGrabAction, ETriggerEvent::Started, this, &AGP_PlayerCharacter::HandleGrabOrDrop);
	}
}

void AGP_PlayerCharacter::AdjustWalkSFXWithSize()
{
	float Pitch = 1.0f;
	float Volume = 0.5f;

	switch (SizeComponent->GetCurrentSize())
	{
	case ESizeState::Tiny:
		Pitch = 1.5f;
		Volume = 0.5f;
		break;

	case ESizeState::Large:
		Pitch = 0.7f;
		Volume = 0.75f;
		break;

	default:
		break;
	}

	UGameplayStatics::PlaySoundAtLocation(this, StepSFX, GetActorLocation(), Volume, Pitch);
}
