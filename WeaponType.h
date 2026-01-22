#pragma once

UENUM(BlueprintType)
enum class EWeaponType : uint8
{
	CS_Sword  UMETA(DisplayName = "Sword"),
	CS_Axe    UMETA(DisplayName = "Axe"),
	CS_Pickaxe   UMETA(DisplayName = "Pickaxe")
};