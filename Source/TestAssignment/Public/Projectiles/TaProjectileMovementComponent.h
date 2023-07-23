// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "TaProjectileMovementComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class TESTASSIGNMENT_API UTaProjectileMovementComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UTaProjectileMovementComponent();
	
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	void MoveCollisionComponent(float DeltaTime);
	
	UFUNCTION()
	void OnHitCallback(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);

protected:
	virtual void BeginPlay() override;

	FVector CalculateNextMoveLocation(float DeltaTime);

	void LimitVelocity();

private:
	void SetRandomParameters();

public:
	UPROPERTY(EditDefaultsOnly)
	bool bRandomParameters;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UPrimitiveComponent* OwnerCollisionComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category=ProjectileSpeed)
	float InitialSpeed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category=ProjectileSpeed)
	float MaxSpeed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category=ProjectileSpeed)
	float BounceRate;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category=ProjectileAcceleration)
	float InitialMass;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category=ProjectileAcceleration)
	float InitialForce;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category=ProjectileAcceleration)
	bool bGravity;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category=ProjectileAcceleration, meta=(EditCondition="bGravity"))
	float GravityScale;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category=PhysicsSubstepping)
	bool bSubstepping;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category=PhysicsSubstepping, meta=(EditCondition="bSubstepping"))
	float SubstepDeltaTime;
	
protected:
	FVector Velocity;
	
	FVector Direction;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category=ProjectileAcceleration, meta=(Units="m/s"))
	float VerticalAcceleration;

	float HorizontalAcceleration;

private:
	float SubstepTimeElapsed;
};
