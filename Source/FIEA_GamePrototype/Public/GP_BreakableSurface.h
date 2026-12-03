// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GP_BreakableSurface.generated.h"

class USoundBase;
class UNiagaraSystem;
class UCameraShakeBase;

UCLASS()
class FIEA_GAMEPROTOTYPE_API AGP_BreakableSurface : public AActor
{
	GENERATED_BODY()
	
public:	

	AGP_BreakableSurface();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Mesh")
	TObjectPtr<UStaticMeshComponent> StaticMesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Effects")
	TObjectPtr<USoundBase> BreakSFX;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Effects")
	TObjectPtr<UNiagaraSystem> BreakVFX;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Effects")
	TSubclassOf<UCameraShakeBase> BreakShake;

	void Break();

};
