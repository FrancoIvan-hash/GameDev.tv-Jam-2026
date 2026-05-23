// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "ConnectionPlayerController.generated.h"

/**
 * 
 */
UCLASS()
class CONNECTIONS_API AConnectionPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	// Input callback functions
	UFUNCTION()
	void Move(const struct FInputActionValue& Value);

	UFUNCTION()
	void Look(const struct FInputActionValue& Value);

	UFUNCTION()
	void JumpStart(const struct FInputActionValue& Value);

	UFUNCTION()
	void Interact(const struct FInputActionValue& Value);

	UFUNCTION()
	void SwitchConnection(const struct FInputActionValue& Value);

	UFUNCTION()
	void UniqueAbility(const struct FInputActionValue& Value);

protected:
	virtual void BeginPlay() override;

	virtual void SetupInputComponent() override;

	// DEBUGGING PURPOSES
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = DEBUGGING)
	bool bInputDebuggingEnabled = true;

	// Input-related members
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Input)
	TObjectPtr<class UInputMappingContext> MainMappingContext;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Input)
	TObjectPtr<class UInputActionsConfig> InputActionsList;

	// Other members
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = Connection)
	TObjectPtr<class AConnectionsPawnBase> CurrentControlledPawn;

	// CHANGE TO VisibleAnywhere after DEBUGGING
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Connection)
	TObjectPtr<class AConnectionsPawnBase> TargetConnectionPawn;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Connection)
	TArray<TObjectPtr<class AConnectionsPawnBase>> AvailableConnections;
	
};
