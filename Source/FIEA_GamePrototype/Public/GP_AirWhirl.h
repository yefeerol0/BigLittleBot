// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GP_AirWhirl.generated.h"

class AGP_PlayerCharacter;
class UBoxComponent;
class UNiagaraComponent;
class UAudioComponent;

UCLASS()
class FIEA_GAMEPROTOTYPE_API AGP_AirWhirl : public AActor
{
	GENERATED_BODY()
	
public:	

	AGP_AirWhirl();
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UBoxComponent> WhirlHitbox;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UNiagaraComponent> WindVFX;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UAudioComponent> WindAudio;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Whirl")
	float WhirlSpeed = 900.f;


protected:

	virtual void BeginPlay() override;

	float WhirlStrength = 6.0f;

	UPROPERTY()
	TObjectPtr<AGP_PlayerCharacter> OverlappingPlayer;

	UFUNCTION()
	void OnWhirlBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void OnWhirlEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

};
