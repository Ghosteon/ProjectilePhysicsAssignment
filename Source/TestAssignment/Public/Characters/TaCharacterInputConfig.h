#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "TaCharacterInputConfig.generated.h"

class UInputMappingContext;
class UInputAction;

UCLASS()
class TESTASSIGNMENT_API UTaCharacterInputConfig : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, Category=Input)
	TObjectPtr<UInputMappingContext> MappingContext;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category=InputAction)
	TObjectPtr<UInputAction> Move;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category=InputAction)
	TObjectPtr<UInputAction> Look;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category=InputAction)
	TObjectPtr<UInputAction> Jump;
};
