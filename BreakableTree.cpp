// Fill out your copyright notice in the Description page of Project Settings.


#include "BreakableTree.h"
#include "Engine/DecalActor.h"
#include "Components/DecalComponent.h"
#include "Materials/MaterialInterface.h"
#include "GeometryCollection/GeometryCollectionComponent.h"


ABreakableTree::ABreakableTree()
{

	Tree = CreateDefaultSubobject<UStaticMeshComponent>("Tree");
	Tree->SetupAttachment(GetRootComponent());

}

void ABreakableTree::OnHit(const FVector& ImpactPoint)
{
	UWorld* World = GetWorld();
	if (World)
	{
		FVector SpawnLocation = ImpactPoint;
		FRotator SpawnRotator = ImpactPoint.Rotation();

		ADecalActor* Decal = World->SpawnActor<ADecalActor>(ADecalActor::StaticClass(), SpawnLocation, SpawnRotator);
		if (Decal && WoodScarMaterial)
		{
			Decal->SetDecalMaterial(WoodScarMaterial);
			Decal->GetDecal()->DecalSize = FVector(60.f, 60.f, 60.f);
			Decal->SetLifeSpan(100.f);
		}
	}
}
