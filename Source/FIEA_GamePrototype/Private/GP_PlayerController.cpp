// Fill out your copyright notice in the Description page of Project Settings.

#include "GP_PlayerController.h"

void AGP_PlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (!PlayerCameraManager)
	{
		return;
	}

	PlayerCameraManager->ViewPitchMin = MinCameraPitch;
	PlayerCameraManager->ViewPitchMax = MaxCameraPitch;
}
