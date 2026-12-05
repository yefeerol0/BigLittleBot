// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GP_SpecialActionComponent.generated.h"

enum class ESizeState : uint8;
class ACharacter;
class USoundBase;
class UAudioComponent;
class UNiagaraSystem;
class UNiagaraComponent;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class FIEA_GAMEPROTOTYPE_API UGP_SpecialActionComponent : public UActorComponent
{
	GENERATED_BODY()

public:

	UGP_SpecialActionComponent();

	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Glide")
	bool IsGliding = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Glide")
	float GlideFallSpeed = 150.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Glide")
	float GlideAirControl = 0.8f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Groundslam")
	float GroundSlamSpeed = -1200.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Groundslam")
	float MinSlamDistance = 400.0f;

	void CheckSpecialActionAvailability(ESizeState CurrentSize);

	void OnJumpReleased();

	void OnLanded(const FHitResult& Hit);

protected:

	virtual void BeginPlay() override;

	UPROPERTY(BlueprintReadOnly, Category = "Ground Slam")
	bool IsSlamming = false;

	bool IsSpecialActionUsed = false;

	float DefaultAirControl = 0.f;

	UPROPERTY()
	TObjectPtr<ACharacter> OwnerCharacter;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animation")
	TObjectPtr<UAnimSequenceBase> DoubleJumpAnim;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animation")
	TObjectPtr<UAnimSequenceBase> SlamLandAnim;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "VFX")
	TObjectPtr<UNiagaraSystem> GroundSlamVFX;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "VFX")
	TObjectPtr<UNiagaraSystem> GlideVFX;

	UPROPERTY()
	TObjectPtr<UNiagaraComponent> GlideVFXComponent;

	UPROPERTY() 
	TObjectPtr<UAudioComponent> GlideSFXComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SFX")
	TObjectPtr<USoundBase> GlideLoopSFX;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SFX")
	TObjectPtr<USoundBase> DoubleJumpSFX;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SFX")
	TObjectPtr<USoundBase> GroundSlamSFX;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SFX")
	TObjectPtr<USoundBase> FailureSFX;

	void SizeSpecialAction(ESizeState CurrentSize);
	void DoubleJump();
	void StartGliding();
	void StopGliding();
	void GroundSlam();
	bool CheckSlamAvailability();

	void PlayActionAnimation(UAnimSequenceBase* AnimToPlay, float PlayRate);
	void PlayActionSound(USoundBase* SoundToPlay);
};
