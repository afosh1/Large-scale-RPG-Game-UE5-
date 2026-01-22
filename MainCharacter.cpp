// Fill out your copyright notice in the Description page of Project Settings.


#include "MainCharacter.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "Weapon.h"
#include "FlashLight.h"
#include "Animation/AnimInstance.h"
#include "Animation/AnimMontage.h"
#include "CharacterAnimInstance.h"
#include "GameFramework/CharacterMovementComponent.h"

// Sets default values
AMainCharacter::AMainCharacter()
{
	PrimaryActorTick.bCanEverTick = true;
	
	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArm->SetupAttachment(GetRootComponent());
	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SpringArm);
	TargetArmLength = 400.f;

}

void AMainCharacter::BeginPlay()
{
	Super::BeginPlay();
}

void AMainCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	SmoothZoom(DeltaTime);
	SmoothRun(DeltaTime);

}

void AMainCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	PlayerInputComponent->BindAxis(FName("MoveForward"), this, &AMainCharacter::MoveForward);
	PlayerInputComponent->BindAxis(FName("Turn"), this, &AMainCharacter::Turn);
	PlayerInputComponent->BindAxis(FName("MoveSide"), this, &AMainCharacter::MoveSide);
	PlayerInputComponent->BindAxis(FName("LookUp"), this, &AMainCharacter::LookUp);
	PlayerInputComponent->BindAxis(FName("Zoom"), this, &AMainCharacter::Zoom);
	
	PlayerInputComponent->BindAction(FName("Run"), EInputEvent::IE_Pressed, this, &AMainCharacter::StartRun);
	PlayerInputComponent->BindAction(FName("Run"), EInputEvent::IE_Released, this, &AMainCharacter::EndRun);
	PlayerInputComponent->BindAction(FName("Jump"), EInputEvent::IE_Pressed ,this, &ACharacter::Jump);
	PlayerInputComponent->BindAction(FName("Equip"), EInputEvent::IE_Pressed, this, &AMainCharacter::E_KeyPressed);
	PlayerInputComponent->BindAction(FName("Attack"), EInputEvent::IE_Pressed, this, &AMainCharacter::LeftMouseClickPressed);
	PlayerInputComponent->BindAction(FName("FlashLightOn"), EInputEvent::IE_Pressed, this, &AMainCharacter::H_keyPressed);
	PlayerInputComponent->BindAction(FName("Defend"), EInputEvent::IE_Pressed, this, &AMainCharacter::RightMouseClickPressedStart);
	PlayerInputComponent->BindAction(FName("Defend"), EInputEvent::IE_Released, this, &AMainCharacter::RightMouseClickPressedEnd);

}

// inputs // 
void AMainCharacter::MoveForward(float Value)
{
	if (Controller && Value != 0 && CharacterState <= ECharacterState::CS_Equipped)
	{
		const FRotator ControlRotation = GetControlRotation();
		const FRotator YawRotation(0.f, ControlRotation.Yaw, 0.f);
		const FVector Direction = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
		AddMovementInput(Direction, Value);
	}
	
}
void AMainCharacter::Turn(float Value)
{
	AddControllerYawInput(Value);
}
void AMainCharacter::MoveSide(float Value)
{
	if (Controller && Value != 0 && CharacterState <= ECharacterState::CS_Equipped)
	{
		const FRotator ControlRotation = GetControlRotation();
		const FRotator YawRotation(0.f, ControlRotation.Yaw, 0.f);
		const FVector Direction = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);
		AddMovementInput(Direction, Value);
	}
}
void AMainCharacter::LookUp(float Value)
{
	AddControllerPitchInput(Value);
}
void AMainCharacter::Zoom(float Value)
{
	if (!SpringArm || FMath::IsNearlyZero(Value)) return;

	// Change the *desired* length instead of instantly applying it
	TargetArmLength = FMath::Clamp(
		TargetArmLength + (100.f * Value),
		100.f,
		1000.f
	);
}
void AMainCharacter::SmoothZoom(float DeltaTime)
{
	if (SpringArm)
	{
		SpringArm->TargetArmLength = FMath::FInterpTo(
			SpringArm->TargetArmLength,
			TargetArmLength,
			DeltaTime,
			8.f
		);
	}
}
bool AMainCharacter::IsEquipped()
{
	return CharacterState == ECharacterState::CS_Equipped;
}
bool AMainCharacter::IsWeaponType(AWeapon* Weapon ,EWeaponType Type)
{
	if (Weapon)
	{
		return Weapon->WeaponType == Type;
	}

	return false;
}
void AMainCharacter::Jump()
{
	ACharacter::Jump();
}
void AMainCharacter::StartRun()
{
	if (bIsAiming)
	{
		if (EquippedItem->Tags.Contains("FlashLight")) return;
	}
	TargetWalkSpeed = 600.f;
}
void AMainCharacter::EndRun()
{
	TargetWalkSpeed = 300.f;

}
void AMainCharacter::SmoothRun(float DeltaTime)
{
	float CurrentSpeed = GetCharacterMovement()->MaxWalkSpeed;
	float NewSpeed = FMath::FInterpTo(CurrentSpeed, TargetWalkSpeed, DeltaTime, WalkSpeedInterpRate);
	GetCharacterMovement()->MaxWalkSpeed = NewSpeed;
}
void AMainCharacter::E_KeyPressed()
{
	if (OverlappingItem)
	{
		EquipItem(OverlappingItem);
	}
}
void AMainCharacter::H_keyPressed()
{
	if (EquippedItem)
	{
		AFlashLight* FlashLight = Cast<AFlashLight>(EquippedItem);
		if (FlashLight)
		{
			FlashLight->ToggleFlashLight(FlashLight->bToggleLight);
			FlashLight->bToggleLight = !FlashLight->bToggleLight;
		}
	}
}
void AMainCharacter::LeftMouseClickPressed()
{
	if (IsEquipped())
	{
		if (EquippedItem)
		{
			AWeapon* EquippedWeapon = Cast<AWeapon>(EquippedItem);
			if (EquippedWeapon)
			{
				if (IsWeaponType(EquippedWeapon,EWeaponType::CS_Axe))
				{
					Attack();
				}
			}
		}
	}
}
void AMainCharacter::RightMouseClickPressedStart()
{
	if (EquippedItem)
	{
		bIsAiming = true;
		if (EquippedItem->Tags.Contains("Weapon"))
		{
			StartDefend();
			return;
		}
		else if (EquippedItem->Tags.Contains("FlashLight"))
		{
			TargetWalkSpeed = 200.f;
			return;
		}

	}
	
}
void AMainCharacter::RightMouseClickPressedEnd()
{
	if (EquippedItem)
	{
		bIsAiming = false;
		if (EquippedItem->Tags.Contains("Weapon"))
		{
			EndDefend();
			return;
		}
		else if (EquippedItem->Tags.Contains("FlashLight"))
		{
			TargetWalkSpeed = 300.f;
			return;
		}
	}
	
}
void AMainCharacter::StartDefend()
{
	if (!IsEquipped()) return;
	PlayMontageSectionLoop(FName("Defend1"), DefendMontage);
	CharacterState = ECharacterState::CS_Defending;
	
}
void AMainCharacter::EndDefend()
{
	if (StopMontage(DefendMontage,0.2f))
	{
		CharacterState = ECharacterState::CS_Equipped;
	}
}
bool AMainCharacter::StopMontage(UAnimMontage* Montage, float BlendOutTime /*=0.2f*/)
{
	if (!Montage) return false;
	USkeletalMeshComponent* MeshComp = GetMetaHumanBody();
	if (!MeshComp) return false;

	if (UAnimInstance* AnimInstance = MeshComp->GetAnimInstance())
	{
		if (AnimInstance->Montage_IsPlaying(Montage))
		{
			AnimInstance->Montage_Stop(BlendOutTime, Montage);
			return true;
		}
	}
	return false;
}
void AMainCharacter::PlayMontageSectionLoop(const FName& SectionName, UAnimMontage* Montage)
{
	if (!Montage) return;
	if (UAnimInstance* AnimInstance = GetMetaHumanBody()->GetAnimInstance())
	{
		AnimInstance->Montage_Play(Montage);
		AnimInstance->Montage_JumpToSection(SectionName, Montage);
		AnimInstance->Montage_SetNextSection(SectionName, SectionName, Montage);
	}
}
void AMainCharacter::PlayMontageSection(const FName& SectionName, UAnimMontage* Montage)
{
	if (!Montage) return;
	if (UAnimInstance* AnimInstance = GetMetaHumanBody()->GetAnimInstance())
	{
		AnimInstance->Montage_Play(Montage);
		AnimInstance->Montage_JumpToSection(SectionName, Montage);
	}
}
AItem* AMainCharacter::GetEquippedItem() const
{
	return EquippedItem;
}
void AMainCharacter::EquipItem(AItem* Item)
{
	USkeletalMeshComponent* BodyMesh = GetMetaHumanBody();
	if (BodyMesh)
	{
		if (Item)
		{
			if (EquippedItem)
			{
				EquippedItem->DisAttachFromSocket();
			}
			Item->Equip(BodyMesh, FName("RightHandSocket"));
			CharacterState = ECharacterState::CS_Equipped;
			EquippedItem = Item;

		}
		
	}
	
}

// overlapping
void AMainCharacter::SetOverlappingItem(class AItem* Item)
{
	OverlappingItem = Item;
}

USkeletalMeshComponent* AMainCharacter::GetMetaHumanBody() 
{
	// Find a component named "Body"
	USkeletalMeshComponent* Body = Cast<USkeletalMeshComponent>(
		GetDefaultSubobjectByName(TEXT("Body")));

	if (!Body)
	{
		// Fallback: search all SkeletalMeshComponents by name
		TArray<USkeletalMeshComponent*> MeshComponents;
		GetComponents<USkeletalMeshComponent>(MeshComponents);
		for (auto* Comp : MeshComponents)
		{
			if (Comp->GetName() == TEXT("Body"))
			{
				Body = Comp;
				break;
			}
		}
	}
	return Body;
}

void AMainCharacter::Attack()
{
	PlayMontageSection(FName("AttackWithAxe1"), AttackMontage);
	CharacterState = ECharacterState::CS_Attacking;

}




