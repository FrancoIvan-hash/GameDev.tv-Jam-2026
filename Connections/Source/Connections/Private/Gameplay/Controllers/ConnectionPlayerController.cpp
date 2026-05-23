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

	AutoReceiveInput = EAutoReceiveInput::Player0; // Ensure this controller receives input from the first player

	CurrentControlledPawn = Cast<AConnectionsPawnBase>(GetPawn());

	if (!CurrentControlledPawn)
	{
		UE_LOG(LogTemp, Error, TEXT("Current pawn is not of type AConnectionsPawnBase on %s."), *GetName());
		return;
	}

	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, FString::Printf(
			TEXT("Controller possessed %s successfully."), *CurrentControlledPawn->GetName()));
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
	if (!CurrentControlledPawn)
	{
		UE_LOG(LogTemp, Error, TEXT("Move input received but CurrentControlledPawn is null on %s."), *GetName());
		return;
	}

	const FVector2D MovementVector = Value.Get<FVector2D>();

	// Find out which way is forward
	const FRotator Rotation = GetControlRotation();
	const FRotator YawRotation(0, Rotation.Yaw, 0);

	// Get forward and right vector
	FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

	CurrentControlledPawn->AddMovementInput(ForwardDirection,MovementVector.Y);
	CurrentControlledPawn->AddMovementInput(RightDirection, MovementVector.X);

}

void AConnectionPlayerController::Look(const FInputActionValue& Value)
{
	if (!CurrentControlledPawn)
	{
		UE_LOG(LogTemp, Error, TEXT("Move input received but CurrentControlledPawn is null on %s."), *GetName());
		return;
	}

	const FVector2D LookVector = Value.Get<FVector2D>();

	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Blue, FString::Printf(TEXT("Look input %s!"), *LookVector.ToString()));
	}

	CurrentControlledPawn->AddControllerPitchInput(LookVector.Y);
	CurrentControlledPawn->AddControllerYawInput(LookVector.X);

}

void AConnectionPlayerController::JumpStart(const FInputActionValue& Value)
{
	if (!CurrentControlledPawn)
	{
		UE_LOG(LogTemp, Error, TEXT("Move input received but CurrentControlledPawn is null on %s."), *GetName());
		return;
	}

	if (CurrentControlledPawn->CanPawnJump() && Value.Get<bool>())
	{
		CurrentControlledPawn->Jump();
		CurrentControlledPawn->SetIsJumping(true);
	}
	else
	{
		CurrentControlledPawn->StopJumping();
		CurrentControlledPawn->SetIsJumping(false);
	}
}

void AConnectionPlayerController::Interact(const FInputActionValue& Value)
{
	if (!CurrentControlledPawn)
	{
		UE_LOG(LogTemp, Error, TEXT("Move input received but CurrentControlledPawn is null on %s."), *GetName());
		return;
	}
}

void AConnectionPlayerController::SwitchConnection(const FInputActionValue& Value)
{
	if (!CurrentControlledPawn)
	{
		UE_LOG(LogTemp, Error, TEXT("Move input received but CurrentControlledPawn is null on %s."), *GetName());
		return;
	}
}

void AConnectionPlayerController::UniqueAbility(const FInputActionValue& Value)
{
	if (!CurrentControlledPawn)
	{
		UE_LOG(LogTemp, Error, TEXT("Move input received but CurrentControlledPawn is null on %s."), *GetName());
		return;
	}

	if (Value.Get<bool>())
	{
		CurrentControlledPawn->PerformUniqueAbility();
	}
}