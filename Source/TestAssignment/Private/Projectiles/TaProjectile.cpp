// Fill out your copyright notice in the Description page of Project Settings.


#include "Projectiles/TaProjectile.h"

#include "Components/SphereComponent.h"
#include "Projectiles/TaProjectileMovementComponent.h"

ATaProjectile::ATaProjectile()
{
	CollisionComponent = CreateDefaultSubobject<USphereComponent>(TEXT("CollisionComponent"));
	CollisionComponent->InitSphereRadius(16.0f);
	CollisionComponent->SetCollisionResponseToAllChannels(ECR_Block);
	SetRootComponent(CollisionComponent);

	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
	MeshComponent->SetupAttachment(CollisionComponent);

	MovementComponent = CreateDefaultSubobject<UTaProjectileMovementComponent>(TEXT("MovementComponent"));
	AddInstanceComponent(MovementComponent);

	MaterialColorParameter = TEXT("Color");

	MinLifeSpan = 5.f;
	MaxLifeSpan = 30.f;
}

void ATaProjectile::PostInitializeComponents()
{
	Super::PostInitializeComponents();
	
	const float RandomLifeSpan = FMath::RandRange(MinLifeSpan, MaxLifeSpan);
	SetLifeSpan(RandomLifeSpan);
	
	SetRandomColor();
}

void ATaProjectile::SetRandomColor()
{
	UMaterialInstanceDynamic* DynamicMaterial = UMaterialInstanceDynamic::Create(MeshComponent->GetMaterial(0), this);
	DynamicMaterial->SetVectorParameterValue(MaterialColorParameter, FLinearColor::MakeRandomColor());
	MeshComponent->SetMaterial(0, DynamicMaterial);
}
