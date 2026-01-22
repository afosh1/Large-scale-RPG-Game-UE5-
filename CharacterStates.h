#pragma once


UENUM(BlueprintType) 
enum class ECharacterState : uint8
{
    CS_Unequipped  UMETA(DisplayName = "Unequipped"),
    CS_Equipped    UMETA(DisplayName = "Equipped"),
    CS_Attacking   UMETA(DisplayName = "Attacking"),
    CS_Defending   UMETA(DisplayName = "Defending")
};