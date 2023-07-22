// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "TaWeaponComponent.generated.h"

class UTaWeaponInputConfig;
class ATaProjectile;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class TESTASSIGNMENT_API UTaWeaponComponent : public USkeletalMeshComponent
{
	GENERATED_BODY()

public:	
	UTaWeaponComponent();

	void Equip();

protected:
	void Fire();

	UPROPERTY(EditDefaultsOnly, Category=Projectile)
	TSubclassOf<ATaProjectile> ProjectileClass;
	
	UPROPERTY(EditDefaultsOnly, Category=Projectile)
	FVector ProjectileOffset;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category=Animation)
	TObjectPtr<UAnimMontage> FireMontage;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName SocketName;
	
	UPROPERTY(EditDefaultsOnly, Category=Input)
	TObjectPtr<UTaWeaponInputConfig> InputConfig;
};
