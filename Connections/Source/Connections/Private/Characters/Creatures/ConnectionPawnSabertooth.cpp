// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/Creatures/ConnectionPawnSabertooth.h"
#include "Components/CapsuleComponent.h"

AConnectionPawnSabertooth::AConnectionPawnSabertooth()
{
	GetCapsuleComponent()->InitCapsuleSize(88.f, 80.0f);
}

void AConnectionPawnSabertooth::BeginPlay()
{
	Super::BeginPlay();
}

void AConnectionPawnSabertooth::PerformUniqueAbility()
{
	Super::PerformUniqueAbility();

	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, FString::Printf(TEXT("Performed unique ability from %s"), *GetName()));
	}
}
