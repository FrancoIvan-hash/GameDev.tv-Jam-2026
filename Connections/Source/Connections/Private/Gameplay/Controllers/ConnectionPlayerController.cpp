// Fill out your copyright notice in the Description page of Project Settings.


#include "Gameplay/Controllers/ConnectionPlayerController.h"
#include "InputMappingContext.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Characters/ConnectionsPawnBase.h"
#include "Data/Input/InputActionsConfig.h"


void AConnectionPlayerController::BeginPlay()
{
	Super::BeginPlay();
		
	// Add the main input mapping context
	
	if (!MainMappingContext)
	{
		UE_LOG(LogTemp, Warning, TEXT("MainMappingContext is not set on %s. Please assign it in the editor."), *GetName());
		return;
	}

	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
	{
		Subsystem->AddMappingContext(MainMappingContext, 0);
	}
}

void AConnectionPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	if (!InputActionsList)
	{
		return;
	}

	if (UEnhancedInputComponent* EnhancedComponent = CastChecked<UEnhancedInputComponent>(InputComponent))
	{
		if (InputActionsList->MoveAction)
		{
			EnhancedComponent->BindAction(InputActionsList->MoveAction, ETriggerEvent::Triggered, this, &AConnectionPlayerController::Move);
		}

		if (InputActionsList->LookAction)
		{
			EnhancedComponent->BindAction(InputActionsList->LookAction, ETriggerEvent::Triggered, this, &AConnectionPlayerController::Look);
		}

		if (InputActionsList->JumpAction)
		{
			EnhancedComponent->BindAction(InputActionsList->JumpAction, ETriggerEvent::Started, this, &AConnectionPlayerController::JumpStart);
		}

		if (InputActionsList->InteractAction)
		{
			EnhancedComponent->BindAction(InputActionsList->InteractAction, ETriggerEvent::Started, this, &AConnectionPlayerController::Interact);
		}

		if (InputActionsList->SwitchAction)
		{
			EnhancedComponent->BindAction(InputActionsList->SwitchAction, ETriggerEvent::Started, this, &AConnectionPlayerController::SwitchConnection);
		}

		if (InputActionsList->AbilityAction)
		{
			EnhancedComponent->BindAction(InputActionsList->AbilityAction, ETriggerEvent::Started, this, &AConnectionPlayerController::UniqueAbility);
		}
	}

}

void AConnectionPlayerController::Move(const FInputActionValue& Value)
{
}

void AConnectionPlayerController::Look(const FInputActionValue& Value)
{
}

void AConnectionPlayerController::JumpStart(const FInputActionValue& Value)
{
}

void AConnectionPlayerController::Interact(const FInputActionValue& Value)
{
}

void AConnectionPlayerController::SwitchConnection(const FInputActionValue& Value)
{
}

void AConnectionPlayerController::UniqueAbility(const FInputActionValue& Value)
{
	if (CurrentControlledPawn && Value.Get<bool>())
	{
		CurrentControlledPawn->PerformUniqueAbility();
	}
}