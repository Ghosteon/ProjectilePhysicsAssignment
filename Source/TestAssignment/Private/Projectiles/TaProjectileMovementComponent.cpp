// Fill out your copyright notice in the Description page of Project Settings.


#include "Projectiles/TaProjectileMovementComponent.h"

UTaProjectileMovementComponent::UTaProjectileMovementComponent()
{
	PrimaryComponentTick.bCanEverTick = true;

	bRandomParameters = true;
	
	OwnerCollisionComponent = nullptr;
	
	InitialSpeed = 1000.f;
	MaxSpeed = 3000.f;
	BounceRate = 0.4f;

	InitialMass = 0.05f;
	InitialForce = 30.f;
	bGravity = true;
	GravityScale = 1.f;

	bSubstepping = false;
	SubstepDeltaTime = 1.f / 120.f;
	SubstepTimeElapsed = 0.f;

	Velocity = FVector(InitialSpeed);
	Direction = FVector::ZeroVector;
	VerticalAcceleration = 9.81f;
	HorizontalAcceleration = 0.f;
}

void UTaProjectileMovementComponent::BeginPlay()
{
	Super::BeginPlay();
	
	if (!OwnerCollisionComponent)
	{
		UPrimitiveComponent* OwnerRootComponent = Cast<UPrimitiveComponent>(GetOwner()->GetRootComponent());
		if (OwnerRootComponent)
		{
			OwnerCollisionComponent = OwnerRootComponent;
		}
	}

	if (ensure(OwnerCollisionComponent))
	{
		OwnerCollisionComponent->OnComponentHit.AddDynamic(this, &UTaProjectileMovementComponent::OnHitCallback);

		Direction = OwnerCollisionComponent->GetForwardVector();
	}
	
	if (bRandomParameters)
	{
		SetRandomParameters();
	}
	
	HorizontalAcceleration = InitialForce / InitialMass;
}

void UTaProjectileMovementComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	MoveCollisionComponent(DeltaTime);
}

void UTaProjectileMovementComponent::OnHitCallback(UPrimitiveComponent* HitComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	const FVector& Normal = Hit.ImpactNormal;

	// Calculating the reflective vector to change the direction
	Direction -= 2.f * (Normal | Direction) * Normal;

	// Accelerating the velocity depending on the surface normal and bounce rate
	Velocity -= (Velocity | Normal) * Normal * BounceRate;
	LimitVelocity();
}

void UTaProjectileMovementComponent::MoveCollisionComponent(float DeltaTime)
{
	FVector NextMoveLocation;
	if (bSubstepping)
	{
		SubstepTimeElapsed += DeltaTime;
		for (; SubstepTimeElapsed >= SubstepDeltaTime; SubstepTimeElapsed -= SubstepDeltaTime)
		{
			NextMoveLocation = CalculateNextMoveLocation(SubstepDeltaTime);
		}
	}
	else
	{
		NextMoveLocation = CalculateNextMoveLocation(DeltaTime);
	}

	OwnerCollisionComponent->SetWorldLocation(NextMoveLocation, true);
}

FVector UTaProjectileMovementComponent::CalculateNextMoveLocation(float DeltaTime)
{
	// If true, apply vertical acceleration to the direction
	if (bGravity)
	{
		Direction.Z -= 0.5f * VerticalAcceleration * GravityScale * DeltaTime;
	}

	// Apply horizontal direction to the velocity
	Velocity.X -= 0.5f * HorizontalAcceleration * DeltaTime;
	Velocity.Y -= 0.5f * HorizontalAcceleration * DeltaTime;
	LimitVelocity();
	
	const FVector NextMoveLocation = OwnerCollisionComponent->GetComponentLocation() + Direction * Velocity * DeltaTime;
	return NextMoveLocation;
}

void UTaProjectileMovementComponent::LimitVelocity()
{
	Velocity = ClampVector(Velocity, FVector::ZeroVector, FVector(MaxSpeed));
}

void UTaProjectileMovementComponent::SetRandomParameters()
{
	InitialSpeed = FMath::RandRange(1000.f, 4000.f);
	MaxSpeed = FMath::RandRange(InitialSpeed * 1.5f, InitialSpeed * 3.f);
		
	BounceRate = FMath::RandRange(0.2f, 0.8f);

	InitialMass = FMath::RandRange(0.01f, 0.1f);
	InitialForce = FMath::RandRange(20.f, 50.f);
	HorizontalAcceleration = InitialForce / InitialMass;
		
	GravityScale = FMath::RandRange(0.1f, 1.f);
}
