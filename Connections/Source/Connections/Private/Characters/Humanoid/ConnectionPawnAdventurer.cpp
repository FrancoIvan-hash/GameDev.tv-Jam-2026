// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/Humanoid/ConnectionPawnAdventurer.h"

void AConnectionPawnAdventurer::BeginPlay()
{
	Super::BeginPlay();
}

void AConnectionPawnAdventurer::PerformUniqueAbility()
{
	Super::PerformUniqueAbility();

	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Yellow, FString::Printf(TEXT("Performed unique ability from %s!"), *GetName()));
	}
}
