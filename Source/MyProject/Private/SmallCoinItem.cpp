// Fill out your copyright notice in the Description page of Project Settings.


#include "SmallCoinItem.h"

ASmallCoinItem::ASmallCoinItem()
{
	PointValue = 20;
	ItemType = "SmallCoin";
}

void ASmallCoinItem::ActiveItem(AActor* Activator)
{
	Super::ActiveItem(Activator);
}
