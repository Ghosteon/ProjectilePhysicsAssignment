// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "TaCharacter.generated.h"

class UTaWeaponComponent;
class UTaCharacterInputConfig;
class UCameraComponent;
struct FInputActionValue;

UCLASS()
class TESTASSIGNMENT_API ATaCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	ATaCharacter();
	
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

protected:
	virtual void BeginPlay() override;

	void Move(const FInputActionValue& Value);
	
	void Look(const FInputActionValue& Value);

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category=Camera)
	TObjectPtr<UCameraComponent> CameraComponent;
	
	UPROPERTY(EditDefaultsOnly, Category=Weapon)
	TObjectPtr<UTaWeaponComponent> WeaponComponent;

	UPROPERTY(EditDefaultsOnly, Category=Input)
	TObjectPtr<UTaCharacterInputConfig> InputConfig;
};
