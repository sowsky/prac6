// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Horizon.generated.h"

UCLASS()
class MYPROJECT_API AHorizon : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AHorizon();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
protected:

	USceneComponent* sceneRoot;
	UStaticMeshComponent* staticMeshComp;
	double startPos;
	UPROPERTY(EditAnywhere)
	double range;
	UPROPERTY(EditAnywhere)
	int speed;
	bool rev;
};
