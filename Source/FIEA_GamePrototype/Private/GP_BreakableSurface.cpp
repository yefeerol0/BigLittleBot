// Fill out your copyright notice in the Description page of Project Settings.

#include "GP_BreakableSurface.h"
#include "Kismet/GameplayStatics.h"
#include "NiagaraFunctionLibrary.h"

AGP_BreakableSurface::AGP_BreakableSurface()
{
	PrimaryActorTick.bCanEverTick = false;

	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Static Mesh"));
	RootComponent = StaticMesh;
}

void AGP_BreakableSurface::Break()
{
	if (BreakSFX)
	{
		UGameplayStatics::PlaySoundAtLocation(this, BreakSFX, GetActorLocation());
	}

	if (BreakVFX)
	{
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(this, BreakVFX, GetActorLocation());
	}

	if (BreakShake)
	{
		UGameplayStatics::PlayWorldCameraShake(this, BreakShake, GetActorLocation(), 500.f, 2000.f);
	}

	Destroy();
}
