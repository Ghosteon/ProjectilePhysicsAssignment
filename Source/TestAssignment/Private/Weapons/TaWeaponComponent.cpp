// Fill out your copyright notice in the Description page of Project Settings.


#include "Weapons/TaWeaponComponent.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/Character.h"
#include "Projectiles/TaProjectile.h"
#include "Weapons/TaWeaponInputConfig.h"

UTaWeaponComponent::UTaWeaponComponent()
{
	ProjectileOffset = FVector(100., 45., 50.);
	SocketName = TEXT("GripPoint");
}

void UTaWeaponComponent::Fire()
{
	const ACharacter* CharacterWeaponOwner = Cast<ACharacter>(GetOwner());
	if (CharacterWeaponOwner == nullptr)
	{
		return;
	}
	
	if (ensure(ProjectileClass))
	{
		const APlayerController* PlayerController = Cast<APlayerController>(CharacterWeaponOwner->GetController());
		const FRotator SpawnRotation = PlayerController->PlayerCameraManager->GetCameraRotation();
		const FVector SpawnLocation = CharacterWeaponOwner->GetActorLocation() + SpawnRotation.RotateVector(ProjectileOffset);
	
		FActorSpawnParameters SpawnParams;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButDontSpawnIfColliding;
	
		GetWorld()->SpawnActor<ATaProjectile>(ProjectileClass, SpawnLocation, SpawnRotation, SpawnParams);
	}

	if (ensure(FireMontage))
	{
		UAnimInstance* CharacterAnimInstance = CharacterWeaponOwner->GetMesh()->GetAnimInstance();
		if (CharacterAnimInstance)
		{
			CharacterAnimInstance->Montage_Play(FireMontage, 1.f);
		}
	}
}

void UTaWeaponComponent::Equip()
{
	if (!ensure(InputConfig->MappingContext))
	{
		return;
	}
	
	const ACharacter* CharacterWeaponOwner = Cast<ACharacter>(GetOwner());
	if (CharacterWeaponOwner == nullptr)
	{
		return;
	}

	APlayerController* PlayerController = Cast<APlayerController>(CharacterWeaponOwner->GetController());
	if (PlayerController)
	{
		UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer());
		if (Subsystem)
		{
			Subsystem->AddMappingContext(InputConfig->MappingContext, 0);
		}

		UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerController->InputComponent);
		if (EnhancedInputComponent)
		{
			EnhancedInputComponent->BindAction(InputConfig->Fire, ETriggerEvent::Triggered, this, &UTaWeaponComponent::Fire);
		}
	}
	
	const FAttachmentTransformRules SocketAttachmentRules(EAttachmentRule::SnapToTarget, true);
	AttachToComponent(CharacterWeaponOwner->GetMesh(), SocketAttachmentRules, SocketName);
}
