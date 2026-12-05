// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GP_PickupComponent.generated.h"

class AGP_PlayerCharacter;
class AGP_ResizableCube;
class UNiagaraSystem;
class UNiagaraComponent;
class USoundBase;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class FIEA_GAMEPROTOTYPE_API UGP_PickupComponent : public UActorComponent
{
	GENERATED_BODY()

public:	

	UGP_PickupComponent();

	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	void GrabOrDrop();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	bool IsHoldingCube = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tuning")
	float GrabDistance = 50.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tuning")
	float CubeScaleSpeed = 6.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "VFX")
	TObjectPtr<UNiagaraSystem> BeamVFX;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SFX")
	TObjectPtr<USoundBase> FailureSFX;

protected:

	virtual void BeginPlay() override;

	UPROPERTY()
	TObjectPtr<AGP_PlayerCharacter> OwnerCharacter;

	UPROPERTY()
	TObjectPtr<AGP_ResizableCube> HeldCube;

	UPROPERTY()
	TObjectPtr<UNiagaraComponent> BeamComponent;

	bool IsCubeScaling = false;

	void GrabCube();
	void DropCube();
	bool DetectCube();
	bool CheckDropAvailability();
	void PlayFailureSound();
};
