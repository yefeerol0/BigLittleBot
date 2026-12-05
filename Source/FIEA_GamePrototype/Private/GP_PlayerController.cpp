// Fill out your copyright notice in the Description page of Project Settings.

#include "GP_PlayerController.h"
#include "EnhancedInputComponent.h"
#include "GP_PauseMenuWidget.h"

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

void AGP_PlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	if (UEnhancedInputComponent* EI = Cast<UEnhancedInputComponent>(InputComponent))
	{
		EI->BindAction(PauseAction, ETriggerEvent::Started, this, &AGP_PlayerController::TogglePause);
	}
}

void AGP_PlayerController::TogglePause()
{
	if (!PauseMenu)
	{
		PauseMenu = CreateWidget<UGP_PauseMenuWidget>(this, PauseMenuClass);
	}

	if (PauseMenu->IsMenuAnimating())
	{
		return;
	}

	if (!PauseMenu->IsMenuOpen())
	{
		PauseGame();
	}
	else
	{
		PauseMenu->PlayMenuAnim();
	}
}

void AGP_PlayerController::ResumeGame()
{
	if (PauseMenu)
	{
		PauseMenu->RemoveFromParent();
	}

	SetPause(false);
	SetInputMode(FInputModeGameOnly());
	bShowMouseCursor = false;
}

void AGP_PlayerController::PauseGame()
{
	PauseMenu->AddToViewport();
	PauseMenu->PlayMenuAnim();
	SetPause(true);
	SetInputMode(FInputModeGameAndUI());
	bShowMouseCursor = true;
}


