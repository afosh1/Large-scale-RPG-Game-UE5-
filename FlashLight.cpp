// Fill out your copyright notice in the Description page of Project Settings.


#include "FlashLight.h"
#include "Components/SpotLightComponent.h"

AFlashLight::AFlashLight()
{

	Tags.Add(FName("FlashLight"));

	Spot_light = CreateDefaultSubobject<USpotLightComponent>(TEXT("Light"));
	Spot_light->SetupAttachment(GetRootComponent());
}

void AFlashLight::ToggleFlashLight(bool Value)
{
	Spot_light->SetVisibility(Value);
}

