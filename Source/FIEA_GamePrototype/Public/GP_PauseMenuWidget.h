// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "GP_PauseMenuWidget.generated.h"

class UWidgetAnimation;

UCLASS()
class FIEA_GAMEPROTOTYPE_API UGP_PauseMenuWidget : public UUserWidget
{
	GENERATED_BODY()

public:

	void PlayMenuAnim();

	bool IsMenuOpen();
	bool IsMenuAnimating();

protected:

	UPROPERTY(Transient, meta = (BindWidgetAnim))
	TObjectPtr<UWidgetAnimation> AppearAnim;

	bool IsOpen = false;

	virtual void OnAnimationFinished_Implementation(const UWidgetAnimation* Animation) override;

};
