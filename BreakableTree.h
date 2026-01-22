// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BreakableItem.h"
#include "BreakableTree.generated.h"


class UGeometryCollectionComponent;

UCLASS()
class SURVIVALGAME_API ABreakableTree : public ABreakableItem
{
	GENERATED_BODY()

public:
	
	ABreakableTree();
	
	void OnHit(const FVector& ImpactPoint);

private:
	
	UPROPERTY(VisibleAnywhere)
	UStaticMeshComponent* Tree;

	UPROPERTY(EditDefaultsOnly, Category = "Decal")
	UMaterialInterface* WoodScarMaterial;


};
