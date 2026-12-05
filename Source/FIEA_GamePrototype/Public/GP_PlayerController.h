// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "GP_PlayerController.generated.h"

class UInputAction;
class UGP_PauseMenuWidget;

UCLASS()
class FIEA_GAMEPROTOTYPE_API AGP_PlayerController : public APlayerController
{

	GENERATED_BODY()

public:



	virtual void BeginPlay() override;

	void ResumeGame();
	void PauseGame();

	UPROPERTY(EditDefaultsOnly, Category = "Camera Pitch")
	float MinCameraPitch = -60.f;

	UPROPERTY(EditDefaultsOnly, Category = "Camera Pitch")
	float MaxCameraPitch = 30.f;

protected:

	virtual void SetupInputComponent() override;

	UPROPERTY(EditDefaultsOnly, Category = "Pause Menu")
	TObjectPtr<UInputAction> PauseAction;

	UPROPERTY(EditDefaultsOnly, Category = "Pause Menu")
	TSubclassOf<UGP_PauseMenuWidget> PauseMenuClass;

	UPROPERTY()
	TObjectPtr<UGP_PauseMenuWidget> PauseMenu;

	void TogglePause();
};
