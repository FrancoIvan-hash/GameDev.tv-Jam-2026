// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/Humanoid/ConnectionPawnDefault.h"

void AConnectionPawnDefault::BeginPlay()
{
	Super::BeginPlay();
}

void AConnectionPawnDefault::PerformUniqueAbility()
{
	Super::PerformUniqueAbility();

	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, FString::Printf(TEXT("Performed Unique Ability from %s!"), *GetName()));
	}

}
