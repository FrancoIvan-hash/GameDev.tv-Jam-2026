// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Characters/ConnectionsPawnBase.h"
#include "ConnectionPawnDefault.generated.h"

/**
 * 
 */
UCLASS()
class CONNECTIONS_API AConnectionPawnDefault : public AConnectionsPawnBase
{
	GENERATED_BODY()

public:
	virtual void BeginPlay() override;

	virtual void PerformUniqueAbility() override;
	
};
