// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GP_ResizableCube.generated.h"

class UStaticMeshComponent;


UCLASS()
class FIEA_GAMEPROTOTYPE_API AGP_ResizableCube : public AActor
{
	GENERATED_BODY()
	
public:	

	AGP_ResizableCube();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Mesh")
	TObjectPtr<UStaticMeshComponent> StaticMesh;

	void SetHeldPhysics(bool IsHeld);

};
