// Fill out your copyright notice in the Description page of Project Settings.

#include "GP_ResizableCube.h"
#include "Components/StaticMeshComponent.h"

AGP_ResizableCube::AGP_ResizableCube()
{
	PrimaryActorTick.bCanEverTick = false;

	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Static Mesh"));
	RootComponent = StaticMesh;
	StaticMesh->SetCollisionProfileName(TEXT("PhysicsActor"));
	StaticMesh->SetSimulatePhysics(true);
	StaticMesh->CanCharacterStepUpOn = ECB_No;
}

void AGP_ResizableCube::SetHeldPhysics(bool IsHeld)
{
	SetActorEnableCollision(!IsHeld);
	StaticMesh->SetSimulatePhysics(!IsHeld);
}

