// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "PickupInterface.h"
#include "CharacterStates.h"
#include "WeaponType.h"
#include "MainCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class AWeapon;
class UAnimMontage;
class UCharacterMovementComponent;

UCLASS()
class SURVIVALGAME_API AMainCharacter : public ACharacter , public IPickupInterface
{
	GENERATED_BODY()

public:
	AMainCharacter();
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	/*<PickUpInterface>*/
	virtual void SetOverlappingItem(class AItem* Item) override;
	/*<PickUpInterface>*/

	USkeletalMeshComponent* GetMetaHumanBody();

	UPROPERTY(BlueprintReadWrite)
	ECharacterState CharacterState = ECharacterState::CS_Unequipped;

	UFUNCTION(BlueprintPure , meta=(BlueprintThreadSafe))
	AItem* GetEquippedItem() const ;
	

protected:
	virtual void BeginPlay() override;

	// inputs // 
	void MoveForward(float Value);
	void Turn(float Value);
	void MoveSide(float Value);
	void LookUp(float Value);
	void StartRun();
	void EndRun();
	void SmoothRun(float DeltaTime);
	void Jump();
	void E_KeyPressed();
	void H_keyPressed();
	void EquipItem(AItem* Item);
	void LeftMouseClickPressed();
	void RightMouseClickPressedStart();
	void RightMouseClickPressedEnd();
	void Attack();
	void StartDefend();
	void EndDefend();
	bool StopMontage(UAnimMontage* Montage, float BlendOutTime);
	void PlayMontageSectionLoop(const FName& SectionName, UAnimMontage* Montage);
	void PlayMontageSection(const FName& SectionName, UAnimMontage* Montage);
	
	

	// Zoom 
	void Zoom(float Value);
	void SmoothZoom(float DeltaTime);


	bool IsEquipped();
	bool IsWeaponType(AWeapon* Weapon, EWeaponType Type);

	float TargetArmLength;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float TargetWalkSpeed = 300.f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float WalkSpeedInterpRate = 5.0f;


	bool bCanWalk = true;
	bool bCanRun = true;
	UPROPERTY(BlueprintReadOnly, Category = "Aim")
	bool bIsAiming = false;



private:
		
	UPROPERTY(VisibleAnywhere, Category = "Camera")
	USpringArmComponent* SpringArm;
	UPROPERTY(VisibleAnywhere, Category = "Camera")
	UCameraComponent* Camera;
	
	UPROPERTY(VisibleInstanceOnly)
	class AItem* OverlappingItem;

	UPROPERTY(VisibleInstanceOnly)
	class AItem* EquippedItem;

	UPROPERTY(EditDefaultsOnly, Category = Montages)
	UAnimMontage* AttackMontage;

	UPROPERTY(EditDefaultsOnly, Category = Montages)
	UAnimMontage* DefendMontage;



	ECharacterState SaveState;
	


};
