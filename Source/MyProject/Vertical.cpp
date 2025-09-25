// Fill out your copyright notice in the Description page of Project Settings.


#include "Vertical.h"

// Sets default values
AVertical::AVertical()
{
	sceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	SetRootComponent(sceneRoot);

	staticMeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	staticMeshComp->SetupAttachment(sceneRoot);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> meshAsset(TEXT("/Game/LevelPrototyping/Meshes/SM_ChamferCube.SM_ChamferCube"));
	if (meshAsset.Succeeded()) {
		staticMeshComp->SetStaticMesh(meshAsset.Object);
	} 
	static ConstructorHelpers::FObjectFinder<UMaterial> materialAsset(TEXT("/Game/StarterContent/Materials/M_Brick_Clay_Old.M_Brick_Clay_Old"));

	if (materialAsset.Succeeded()) {
		staticMeshComp->SetMaterial(0,materialAsset.Object);
	}

	speed = 50;
	range = 500;
	startPos = GetActorLocation().Z;

	PrimaryActorTick.bCanEverTick = true;
	rev = false;
}

// Called when the game starts or when spawned
void AVertical::BeginPlay()
{
	Super::BeginPlay();

}

// Called every frame
void AVertical::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!rev) {
		FVector worldOffset(0.f, 0.f, speed * DeltaTime);
		AddActorWorldOffset(worldOffset);
		if (GetActorLocation().Z >= startPos + range) {
			rev = true;
		}
	}
	else if (rev) {
		FVector worldOffset(0.f, 0.f, -speed * DeltaTime);
		AddActorWorldOffset(worldOffset);
		if (GetActorLocation().Z <= startPos ) {
			rev = false;
		}
	}



}

