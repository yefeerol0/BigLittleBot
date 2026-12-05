// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GP_SizeComponent.generated.h"

class UMaterial;
class UNiagaraSystem;
class USoundBase;

UENUM(BlueprintType)
enum class ESizeState : uint8
{
	Tiny,
	Regular,
	Large
};

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class FIEA_GAMEPROTOTYPE_API UGP_SizeComponent : public UActorComponent
{
	GENERATED_BODY()

public:	

	UGP_SizeComponent();

	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	ESizeState GetCurrentSize() const;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Cooldown Material")
	TObjectPtr<UMaterial> SizeChangeOverlay;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "VFX")
	TObjectPtr<UNiagaraSystem> SizeChangeVFX;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SFX")
	TObjectPtr<USoundBase> GrowSFX;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SFX")
	TObjectPtr<USoundBase> ShrinkSFX;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SFX")
	TObjectPtr<USoundBase> FailureSFX;

	void Grow();
	void Shrink();

protected:

	ESizeState CurrentSizeState = ESizeState::Regular;

	bool CheckSizeChange(ESizeState NewSize);
	bool DrawCapsuleTrace(float Radius, float CurrentHalfHeight, float NewHalfHeight);

	ESizeState IncreaseSizeState();
	ESizeState DecreaseSizeState();

	float GetScaleForState(ESizeState State);

	void PlayFailureSound();

	// == COOLDOWN ==
	
	UPROPERTY(EditAnywhere, Category = "Size")
	float SizeChangeCooldown = 1.2f;

	bool IsChangeOnCooldown = false;

	FTimerHandle CooldownTimerHandle;

	void OnCooldownFinished();

	void SetOverlay(UMaterial* Material);

	// == GROWING / SHRINKING ANIMATION ==

	UPROPERTY(EditAnywhere, Category = "Size")
	float ScaleSpeed = 5.0f;

	float TargetScale = 1.0f;

	void PlaySizeChangingEffects(bool IsGrowing);
};
