// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Item.h"
#include "FlashLight.generated.h"

class USpotLightComponent;

UCLASS()
class SURVIVALGAME_API AFlashLight : public AItem
{
	GENERATED_BODY()

public:
	AFlashLight();
	bool bToggleLight = false;
	
	UPROPERTY(VisibleAnywhere)
	USpotLightComponent* Spot_light;

	void ToggleFlashLight(bool Value);
};
