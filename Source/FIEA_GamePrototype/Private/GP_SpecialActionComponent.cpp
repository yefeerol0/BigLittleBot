// Fill out your copyright notice in the Description page of Project Settings.

#include "GP_SpecialActionComponent.h"
#include "GP_SizeComponent.h"
#include "GP_PlayerCharacter.h"
#include "GP_BreakableSurface.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/CapsuleComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Components/AudioComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraComponent.h"

UGP_SpecialActionComponent::UGP_SpecialActionComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = false;
}

void UGP_SpecialActionComponent::BeginPlay()
{
	Super::BeginPlay();

	OwnerCharacter = Cast<ACharacter>(GetOwner());
	DefaultAirControl = OwnerCharacter->GetCharacterMovement()->AirControl;
}

void UGP_SpecialActionComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (IsGliding)
	{
		FVector& Velocity = OwnerCharacter->GetCharacterMovement()->Velocity;
		Velocity.Z = FMath::Max(Velocity.Z, -GlideFallSpeed);
	}
}

void UGP_SpecialActionComponent::CheckSpecialActionAvailability(ESizeState CurrentSize)
{
	if (CurrentSize == ESizeState::Regular)
	{
		StartGliding();
		return;
	}

	if (!IsSpecialActionUsed)
	{
		IsSpecialActionUsed = true;
		SizeSpecialAction(CurrentSize);
	}
}

void UGP_SpecialActionComponent::OnJumpReleased()
{
	StopGliding();
}

void UGP_SpecialActionComponent::OnLanded(const FHitResult& Hit)
{
	StopGliding();
	IsSpecialActionUsed = false;

	if (!IsSlamming)
	{
		return;
	}

	IsSlamming = false;

	UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), GroundSlamVFX, Hit.ImpactPoint);
	PlayActionAnimation(SlamLandAnim, 1.0f);

	AGP_BreakableSurface* Surface = Cast<AGP_BreakableSurface>(Hit.GetActor());

	if (Surface)
	{
		Surface->Break();
	}
}

void UGP_SpecialActionComponent::SizeSpecialAction(ESizeState CurrentSize)
{
	switch (CurrentSize)
	{
		case ESizeState::Tiny:
			DoubleJump();
			break;

		case ESizeState::Regular:
			// This case is handled in CheckSpecialActionAvailability.
			break;

		case ESizeState::Large:
			GroundSlam();
			break;
	}
}

void UGP_SpecialActionComponent::DoubleJump()
{
	OwnerCharacter->LaunchCharacter(FVector(0, 0, OwnerCharacter->GetCharacterMovement()->JumpZVelocity), false, true);
	PlayActionSound(DoubleJumpSFX);
	PlayActionAnimation(DoubleJumpAnim, 1.0f);
}

void UGP_SpecialActionComponent::StartGliding()
{
	IsGliding = true;
	IsSlamming = false;

	OwnerCharacter->GetCharacterMovement()->AirControl = GlideAirControl;

	SetComponentTickEnabled(true);

	GlideSFXComponent = UGameplayStatics::SpawnSoundAttached(GlideLoopSFX, OwnerCharacter->GetRootComponent());

	GlideVFXComponent = UNiagaraFunctionLibrary::SpawnSystemAttached
	(GlideVFX, OwnerCharacter->GetRootComponent(), NAME_None, FVector::ZeroVector, 
	FRotator::ZeroRotator, EAttachLocation::SnapToTarget, true);
}

void UGP_SpecialActionComponent::StopGliding()
{
	IsGliding = false;
	OwnerCharacter->GetCharacterMovement()->AirControl = DefaultAirControl;

	SetComponentTickEnabled(false);

	if (GlideVFXComponent)
	{
		GlideVFXComponent->Deactivate();
		GlideVFXComponent = nullptr;
	}

	if (GlideSFXComponent)
	{
		GlideSFXComponent->FadeOut(0.25f, 0.0f); 
		GlideSFXComponent = nullptr;
	}
}

void UGP_SpecialActionComponent::GroundSlam()
{
	if (!CheckSlamAvailability())
	{
		IsSpecialActionUsed = false;
		PlayActionSound(FailureSFX);
		return;
	}

	OwnerCharacter->LaunchCharacter(FVector(0, 0, GroundSlamSpeed), true, true);

	PlayActionSound(GroundSlamSFX);
	IsSlamming = true;
}

bool UGP_SpecialActionComponent::CheckSlamAvailability()
{
	FVector TraceStart = OwnerCharacter->GetActorLocation();
	FVector TraceEnd = TraceStart + FVector(0, 0, -MinSlamDistance);

	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(OwnerCharacter);

	float TraceRadius = OwnerCharacter->GetCapsuleComponent()->GetScaledCapsuleRadius() * 0.9f;
	FCollisionShape Sphere = FCollisionShape::MakeSphere(TraceRadius);

	bool FarEnoughToSlam = !GetWorld()->SweepTestByChannel(TraceStart, TraceEnd, FQuat::Identity,
							ECollisionChannel::ECC_WorldStatic, Sphere, QueryParams);

	return FarEnoughToSlam;
}

void UGP_SpecialActionComponent::PlayActionAnimation(UAnimSequenceBase* AnimToPlay, float PlayRate)
{
	if (UAnimInstance* AnimInstance = OwnerCharacter->GetMesh()->GetAnimInstance())
	{
		AnimInstance->PlaySlotAnimationAsDynamicMontage(AnimToPlay, TEXT("DefaultSlot"), 0.1f, 0.2f, PlayRate);
	}
}

void UGP_SpecialActionComponent::PlayActionSound(USoundBase* SoundToPlay)
{
	if (!SoundToPlay)
	{
		return;
	}

	UGameplayStatics::PlaySoundAtLocation(this, SoundToPlay, OwnerCharacter->GetActorLocation());
}
