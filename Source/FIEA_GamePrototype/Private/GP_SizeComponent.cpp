// Fill out your copyright notice in the Description page of Project Settings.

#include "GP_SizeComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/Character.h"
#include "TimerManager.h"
#include "Kismet/GameplayStatics.h"
#include "NiagaraFunctionLibrary.h"

UGP_SizeComponent::UGP_SizeComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = false;
}

void UGP_SizeComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	float CurrentScale = GetOwner()->GetActorScale3D().Z;
	float NewScale = FMath::FInterpTo(CurrentScale, TargetScale, DeltaTime, ScaleSpeed);
	
	GetOwner()->SetActorScale3D(FVector(NewScale));

	if (FMath::IsNearlyEqual(NewScale, TargetScale, 0.01f))
	{
		GetOwner()->SetActorScale3D(FVector(TargetScale));
		SetComponentTickEnabled(false);

		GetWorld()->GetTimerManager().SetTimer(CooldownTimerHandle, this, 
		&UGP_SizeComponent::OnCooldownFinished, SizeChangeCooldown, false);
	}
}

void UGP_SizeComponent::Grow()
{
	if (IsChangeOnCooldown)
	{
		PlayFailureSound();
		return;
	}

	ESizeState NewSize = IncreaseSizeState();

	if (NewSize == CurrentSizeState)
	{
		return;
	}

	if (!CheckSizeChange(NewSize))
	{
		PlayFailureSound();
		return;
	}

	TargetScale = GetScaleForState(NewSize);
	CurrentSizeState = NewSize;
	IsChangeOnCooldown = true;
	SetOverlay(SizeChangeOverlay);
	PlaySizeChangingEffects(true);
	SetComponentTickEnabled(true);

}

void UGP_SizeComponent::Shrink()
{
	if (IsChangeOnCooldown)
	{
		PlayFailureSound();
		return;
	}

	ESizeState NewSize = DecreaseSizeState();

	if (NewSize == CurrentSizeState)
	{
		return;
	}

	if (!CheckSizeChange(NewSize))
	{
		PlayFailureSound();
		return;
	}

	TargetScale = GetScaleForState(NewSize);
	CurrentSizeState = NewSize;
	IsChangeOnCooldown = true;
	SetOverlay(SizeChangeOverlay);
	PlaySizeChangingEffects(false);
	SetComponentTickEnabled(true);
}

bool UGP_SizeComponent::CheckSizeChange(ESizeState NewSize)
{
	UCapsuleComponent* Capsule = GetOwner()->FindComponentByClass<UCapsuleComponent>();

	if (!Capsule)
	{
		return false;
	}

	float NewScale = GetScaleForState(NewSize);
	float NewRadius = Capsule->GetUnscaledCapsuleRadius() * NewScale;
	float NewHalfHeight = Capsule->GetUnscaledCapsuleHalfHeight() * NewScale;
	float CurrentHalfHeight = Capsule->GetScaledCapsuleHalfHeight();

	return DrawCapsuleTrace(NewRadius, CurrentHalfHeight, NewHalfHeight);
}

bool UGP_SizeComponent::DrawCapsuleTrace(float Radius, float CurrentHalfHeight, float NewHalfHeight)
{
	AActor* Owner = GetOwner();

	FCollisionQueryParams Params;
	Params.AddIgnoredActor(Owner);

	FVector TraceLocation = Owner->GetActorLocation();

	TraceLocation.Z += NewHalfHeight - CurrentHalfHeight;

	FCollisionShape CharacterCapsule = FCollisionShape::MakeCapsule(Radius, NewHalfHeight);

	bool doesFit = !GetWorld()->OverlapBlockingTestByChannel
		(TraceLocation, Owner->GetActorQuat(),ECC_Pawn, CharacterCapsule, Params);

	return doesFit;
}

ESizeState UGP_SizeComponent::IncreaseSizeState()
{
	uint8 Value = static_cast<uint8>(CurrentSizeState);
	Value = FMath::Clamp(Value + 1, 0, 2);

	return static_cast<ESizeState>(Value);
}

ESizeState UGP_SizeComponent::DecreaseSizeState()
{
	uint8 Value = static_cast<uint8>(CurrentSizeState);
	Value = FMath::Clamp(Value - 1, 0, 2);

	return static_cast<ESizeState>(Value);
}

float UGP_SizeComponent::GetScaleForState(ESizeState State)
{
	switch (State)
	{
	case ESizeState::Tiny:  
		return 0.5f;

	case ESizeState::Large: 
		return 2.0f;

	default:                
		return 1.0f;
	}
}

void UGP_SizeComponent::PlayFailureSound()
{
	UGameplayStatics::PlaySoundAtLocation(this, FailureSFX, GetOwner()->GetActorLocation());
}

void UGP_SizeComponent::OnCooldownFinished()
{
	IsChangeOnCooldown = false;
	SetOverlay(nullptr);
}

void UGP_SizeComponent::SetOverlay(UMaterial* Material)
{
	if (ACharacter* Character = Cast<ACharacter>(GetOwner()))
	{
		Character->GetMesh()->SetOverlayMaterial(Material);
	}
}

void UGP_SizeComponent::PlaySizeChangingEffects(bool IsGrowing)
{
	FVector OwnerLocation = GetOwner()->GetActorLocation();
	FRotator OwnerRotation = GetOwner()->GetActorRotation();

	if (IsGrowing)
	{
		UGameplayStatics::PlaySoundAtLocation(this, GrowSFX, OwnerLocation);
	}
	else
	{
		UGameplayStatics::PlaySoundAtLocation(this, ShrinkSFX, OwnerLocation);
	}

	UNiagaraFunctionLibrary::SpawnSystemAtLocation(
	GetWorld(), SizeChangeVFX, OwnerLocation, OwnerRotation);
}

ESizeState UGP_SizeComponent::GetCurrentSize() const
{
	return CurrentSizeState;
}