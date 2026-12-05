// Fill out your copyright notice in the Description page of Project Settings.

#include "GP_PauseMenuWidget.h"
#include "GP_PlayerController.h"

void UGP_PauseMenuWidget::PlayMenuAnim()
{
	if (!IsOpen)
	{
		PlayAnimation(AppearAnim);
	}
	else
	{
		PlayAnimationReverse(AppearAnim);
	}

	IsOpen = !IsOpen;
}

bool UGP_PauseMenuWidget::IsMenuOpen()
{
	return IsOpen;
}

bool UGP_PauseMenuWidget::IsMenuAnimating()
{
	return IsAnimationPlaying(AppearAnim);
}

void UGP_PauseMenuWidget::OnAnimationFinished_Implementation(const UWidgetAnimation* Animation)
{
	Super::OnAnimationFinished_Implementation(Animation);

	AGP_PlayerController* PlayerController = Cast<AGP_PlayerController>(GetOwningPlayer());

	if (PlayerController && Animation == AppearAnim && !IsOpen)
	{
		PlayerController->ResumeGame();
	}
}
