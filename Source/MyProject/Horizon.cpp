// Fill out your copyright notice in the Description page of Project Settings.


#include "Horizon.h"

// Sets default values
AHorizon::AHorizon()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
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
		staticMeshComp->SetMaterial(0, materialAsset.Object);
	}

	speed = 50;
	range = 500;
	startPos = GetActorLocation().Y;
	rev = false;
}

// Called when the game starts or when spawned
void AHorizon::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AHorizon::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (!rev) {
		FVector worldOffset(0.f, speed * DeltaTime, 0.f);
		AddActorWorldOffset(worldOffset);
		if (GetActorLocation().Y >= startPos + range) {
			rev = true;
		}
	}
	else if (rev) {
		FVector worldOffset(0.f, -speed * DeltaTime, 0.f);
		AddActorWorldOffset(worldOffset);
		if (GetActorLocation().Y <= startPos) {
			rev = false;
		}
	}
}

