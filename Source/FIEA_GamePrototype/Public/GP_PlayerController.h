// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "GP_PlayerController.generated.h"

UCLASS()
class FIEA_GAMEPROTOTYPE_API AGP_PlayerController : public APlayerController
{
	GENERATED_BODY()

	virtual void BeginPlay() override;

	UPROPERTY(EditDefaultsOnly, Category = "Camera Pitch")
	float MinCameraPitch = -60.f;

	UPROPERTY(EditDefaultsOnly, Category = "Camera Pitch")
	float MaxCameraPitch = 30.f;
};
