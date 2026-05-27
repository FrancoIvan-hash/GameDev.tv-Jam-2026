// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Characters/ConnectionsPawnBase.h"
#include "ConnectionPawnSabertooth.generated.h"

/**
 * 
 */
UCLASS()
class CONNECTIONS_API AConnectionPawnSabertooth : public AConnectionsPawnBase
{
	GENERATED_BODY()
	
public:
	AConnectionPawnSabertooth();

	virtual void BeginPlay() override;

	virtual void PerformUniqueAbility() override;

};
