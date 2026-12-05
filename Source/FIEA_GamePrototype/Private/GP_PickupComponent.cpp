// Fill out your copyright notice in the Description page of Project Settings.

#include "GP_PickupComponent.h"
#include "GP_PlayerCharacter.h"
#include "GP_ResizableCube.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/CapsuleComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraComponent.h"
#include "Kismet/GameplayStatics.h"

UGP_PickupComponent::UGP_PickupComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = false;
}

void UGP_PickupComponent::BeginPlay()
{
	Super::BeginPlay();

	OwnerCharacter = Cast<AGP_PlayerCharacter>(GetOwner());

}

void UGP_PickupComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	BeamComponent->SetVariableVec3(TEXT("User.BeamEnd"), HeldCube->GetActorLocation());

	if (IsCubeScaling)
	{
		float CurrentScale = HeldCube->GetActorRelativeScale3D().Z;
		float NewScale = FMath::FInterpTo(CurrentScale, 1.0f, DeltaTime, CubeScaleSpeed);

		HeldCube->SetActorRelativeScale3D(FVector(NewScale));

		if (FMath::IsNearlyEqual(NewScale, 1.0f, 0.01f))
		{
			HeldCube->SetActorRelativeScale3D(FVector(1.0f));
			IsCubeScaling = false;
		}
	}
}

void UGP_PickupComponent::GrabOrDrop()
{
	if (IsCubeScaling)
	{
		return;
	}

	if (!IsHoldingCube)
	{
		GrabCube();
	}
	else
	{
		DropCube();
	}
}

void UGP_PickupComponent::GrabCube()
{
	if (OwnerCharacter->GetCharacterMovement()->IsFalling())
	{
		PlayFailureSound();
		return;
	}

	if (!DetectCube())
	{
		PlayFailureSound();
		return;
	}

	if (OwnerCharacter->GetMovementBase() == HeldCube->StaticMesh)
	{
		PlayFailureSound();
		return;
	}

	HeldCube->SetHeldPhysics(true);
	HeldCube->AttachToComponent(OwnerCharacter->HoldPoint, FAttachmentTransformRules::SnapToTargetNotIncludingScale);

	IsHoldingCube = true;

	IsCubeScaling = true;

	BeamComponent = UNiagaraFunctionLibrary::SpawnSystemAttached(BeamVFX, OwnerCharacter->GetMesh(), TEXT("PalmI_R"),
					FVector::ZeroVector, FRotator::ZeroRotator, EAttachLocation::SnapToTarget, true);
	
	BeamComponent->SetVariableVec3(TEXT("User.BeamEnd"), HeldCube->GetActorLocation());
	SetComponentTickEnabled(true);

}

void UGP_PickupComponent::DropCube()
{
	if (!CheckDropAvailability())
	{
		PlayFailureSound();
		return;
	}

	HeldCube->DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
	HeldCube->SetHeldPhysics(false);

	IsHoldingCube = false;

	SetComponentTickEnabled(false);

	BeamComponent->DestroyComponent();
	BeamComponent = nullptr;
}

bool UGP_PickupComponent::DetectCube()
{
	bool IsCubeFound = false;

	FHitResult HitResult;
	FVector StartTrace = OwnerCharacter->GetActorLocation();
	FVector EndTrace = StartTrace + (OwnerCharacter->GetActorForwardVector() * GrabDistance);
	FCollisionShape CharacterCapsule = OwnerCharacter->GetCapsuleComponent()->GetCollisionShape();

	GetWorld()->SweepSingleByObjectType(HitResult, StartTrace, EndTrace, FQuat::Identity,
				FCollisionObjectQueryParams(ECC_PhysicsBody), CharacterCapsule);

	HeldCube = Cast<AGP_ResizableCube>(HitResult.GetActor());

	if (HeldCube)
	{
		IsCubeFound = true;
	}

	return IsCubeFound;
}

bool UGP_PickupComponent::CheckDropAvailability()
{
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(OwnerCharacter);

	FVector TraceLocation = HeldCube->GetActorLocation();

	FCollisionShape ControlBox = FCollisionShape::MakeBox(HeldCube->GetActorScale3D() * 45.0f);

	bool doesFit = !GetWorld()->OverlapBlockingTestByChannel(TraceLocation, 
					OwnerCharacter->GetActorQuat(), ECC_Pawn, ControlBox, Params);

	return doesFit;
}

void UGP_PickupComponent::PlayFailureSound()
{
	UGameplayStatics::PlaySoundAtLocation(this, FailureSFX, GetOwner()->GetActorLocation());
}


