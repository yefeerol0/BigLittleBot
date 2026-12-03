// Fill out your copyright notice in the Description page of Project Settings.

#include "GP_AirWhirl.h"
#include "GP_PlayerCharacter.h"
#include "GP_SpecialActionComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/BoxComponent.h"
#include "Components/AudioComponent.h"
#include "NiagaraComponent.h"

AGP_AirWhirl::AGP_AirWhirl()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = false;

	WhirlHitbox = CreateDefaultSubobject<UBoxComponent>(TEXT("Whirl Hitbox"));
	RootComponent = WhirlHitbox;
	WhirlHitbox->SetBoxExtent(FVector(400.f, 150.f, 150.f));

	WindVFX = CreateDefaultSubobject<UNiagaraComponent>(TEXT("Wind VFX"));
	WindVFX->SetupAttachment(WhirlHitbox);

	WindAudio = CreateDefaultSubobject<UAudioComponent>(TEXT("Wind Audio"));
	WindAudio->SetupAttachment(WhirlHitbox);
}

void AGP_AirWhirl::BeginPlay()
{
	Super::BeginPlay();

	WhirlHitbox->OnComponentBeginOverlap.AddDynamic(this, &AGP_AirWhirl::OnWhirlBeginOverlap);
	WhirlHitbox->OnComponentEndOverlap.AddDynamic(this, &AGP_AirWhirl::OnWhirlEndOverlap);

}

void AGP_AirWhirl::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!OverlappingPlayer->SpecialActionComponent->IsGliding)
	{
		return;
	}

	FVector& PlayerVelocity = OverlappingPlayer->GetCharacterMovement()->Velocity;
	FVector TargetVelocity = GetActorForwardVector() * WhirlSpeed;

	PlayerVelocity = FMath::VInterpTo(PlayerVelocity, TargetVelocity, DeltaTime, WhirlStrength);

}

void AGP_AirWhirl::OnWhirlBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (AGP_PlayerCharacter* Player = Cast<AGP_PlayerCharacter>(OtherActor))
	{
		OverlappingPlayer = Player;
		SetActorTickEnabled(true);
	}
}

void AGP_AirWhirl::OnWhirlEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (OtherActor == OverlappingPlayer)
	{
		OverlappingPlayer = nullptr;
		SetActorTickEnabled(false);
	}
}



