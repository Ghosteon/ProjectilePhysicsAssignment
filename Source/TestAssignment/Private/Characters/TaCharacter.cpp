// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/TaCharacter.h"

#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Characters/TaCharacterInputConfig.h"
#include "Weapons/TaWeaponComponent.h"

ATaCharacter::ATaCharacter()
{
	GetCapsuleComponent()->InitCapsuleSize(55.f, 96.f);
	
	CameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("CameraComponent"));
	CameraComponent->SetupAttachment(GetCapsuleComponent());
	CameraComponent->SetRelativeLocation(FVector(-10., 0., 60.));
	CameraComponent->bUsePawnControlRotation = true;
	
	GetMesh()->SetupAttachment(CameraComponent);
	GetMesh()->SetRelativeLocation(FVector(-30., -0., -150.));

	WeaponComponent = CreateDefaultSubobject<UTaWeaponComponent>(TEXT("WeaponComponent"));
	WeaponComponent->SetupAttachment(GetCapsuleComponent());
}

void ATaCharacter::BeginPlay()
{
	Super::BeginPlay();

	if (!ensure(InputConfig->MappingContext))
	{
		return;
	}
	
	const APlayerController* PlayerController = Cast<APlayerController>(Controller);
	if (PlayerController)
	{
		UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer());
		if (Subsystem)
		{
			Subsystem->AddMappingContext(InputConfig->MappingContext, 0);
		}
	}

	WeaponComponent->Equip();
}

void ATaCharacter::Move(const FInputActionValue& Value)
{
	const FVector2D MovementVector = Value.Get<FVector2D>();
	if (Controller != nullptr)
	{
		AddMovementInput(GetActorForwardVector(), MovementVector.Y);
		AddMovementInput(GetActorRightVector(), MovementVector.X);
	}
}

void ATaCharacter::Look(const FInputActionValue& Value)
{
	const FVector2D LookAxisVector = Value.Get<FVector2D>();
	if (Controller != nullptr)
	{
		AddControllerYawInput(LookAxisVector.X);
		AddControllerPitchInput(LookAxisVector.Y);
	}
}

void ATaCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(PlayerInputComponent);
	if (EnhancedInputComponent)
	{
		EnhancedInputComponent->BindAction(InputConfig->Move, ETriggerEvent::Triggered, this, &ATaCharacter::Move);
		
		EnhancedInputComponent->BindAction(InputConfig->Look, ETriggerEvent::Triggered, this, &ATaCharacter::Look);
		
		EnhancedInputComponent->BindAction(InputConfig->Jump, ETriggerEvent::Triggered, this, &ACharacter::Jump);
		EnhancedInputComponent->BindAction(InputConfig->Jump, ETriggerEvent::Completed, this, &ACharacter::StopJumping);
	}
}
