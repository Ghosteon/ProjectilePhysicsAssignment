#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "TaWeaponInputConfig.generated.h"

class UInputMappingContext;
class UInputAction;

UCLASS()
class TESTASSIGNMENT_API UTaWeaponInputConfig : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, Category=Input)
	TObjectPtr<UInputMappingContext> MappingContext;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category=InputAction)
	TObjectPtr<UInputAction> Fire;
};
