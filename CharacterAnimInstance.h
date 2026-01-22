// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "CharacterAnimInstance.generated.h"

class AMainCharacter;
class UCharacterMovementComponent;
class AItem;


UCLASS()
class SURVIVALGAME_API UCharacterAnimInstance : public UAnimInstance
{
	GENERATED_BODY()
	

public:

	virtual void NativeInitializeAnimation() override;
	virtual void NativeUpdateAnimation(float DeltaSeconds) override;

	UPROPERTY(BlueprintReadWrite)
	AMainCharacter* MainCharacter;

	UPROPERTY(BlueprintReadWrite)
	UCharacterMovementComponent* CharacterMovement;

	UPROPERTY(BlueprintReadWrite, Category = "Movement")
	float GroundSpeed;

	UPROPERTY(BlueprintReadOnly, Category = "Movement")
	bool IsFalling;

	UPROPERTY(BlueprintReadWrite, Category = "Tags")
	FName EquippedItemTag = FName("None");

	

	

	
};
