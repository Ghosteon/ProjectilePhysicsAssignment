// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TaProjectile.generated.h"

class USphereComponent;
class UTaProjectileMovementComponent;

UCLASS()
class TESTASSIGNMENT_API ATaProjectile : public AActor
{
	GENERATED_BODY()

public:
	ATaProjectile();

protected:
	virtual void PostInitializeComponents() override;

	void SetRandomColor();
	
	UPROPERTY(VisibleDefaultsOnly)
	TObjectPtr<USphereComponent> CollisionComponent;
	
	UPROPERTY(VisibleDefaultsOnly)
	TObjectPtr<UStaticMeshComponent> MeshComponent;

	UPROPERTY(VisibleAnywhere, Category=Movement)
	TObjectPtr<UTaProjectileMovementComponent> MovementComponent;

	UPROPERTY(EditDefaultsOnly, Category=RandomParameters)
	FName MaterialColorParameter;

	UPROPERTY(EditDefaultsOnly, Category=RandomParameters)
	float MinLifeSpan;
	
	UPROPERTY(EditDefaultsOnly, Category=RandomParameters)
	float MaxLifeSpan;
};
