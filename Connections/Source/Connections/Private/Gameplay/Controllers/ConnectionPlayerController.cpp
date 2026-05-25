// Fill out your copyright notice in the Description page of Project Settings.


#include "Gameplay/Controllers/ConnectionPlayerController.h"
#include "InputMappingContext.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Characters/ConnectionsPawnBase.h"
#include "Data/Input/InputActionsConfig.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Math/Color.h"
#include "Camera/CameraComponent.h"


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

	// Add first possessed pawn to available connections list
	AvailableConnections.AddUnique(CurrentControlledPawn);
	CheckConnectionPawnIndex();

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

	CurrentControlledPawn->AddMovementInput(ForwardDirection, MovementVector.Y);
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
	else // not sure if this ever gets called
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

	// Do sphere trace single for objects of type Interact 
	FHitResult HitResult;
	// maybe add a public function to get camera component from pawn instead of assuming it has one?
	InteractStartTrace = CurrentControlledPawn->GetActorLocation();
	InteractEndTrace = InteractStartTrace + (CurrentControlledPawn->GetActorForwardVector() * 200.f); // change value to variable
	TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypes = {UEngineTypes::ConvertToObjectType(ECollisionChannel::ECC_GameTraceChannel1)};
	TArray<AActor*> ActorsToIgnore = { CurrentControlledPawn };

	bool bHitSuccessful = UKismetSystemLibrary::SphereTraceSingleForObjects(
		this,							// world context
		InteractStartTrace,				// start
		InteractEndTrace,				// end
		InteractTraceRadius,			// radius
		ObjectTypes,					// array of object types to trace for
		false,							// trace complex
		ActorsToIgnore,					// actors to ignore
		EDrawDebugTrace::ForDuration,	// debug draw type
		HitResult,						// out hit result
		true,							// ignore self
		FLinearColor::Red,				// trace color
		FLinearColor::Green,			// hit color	
		2.f								// debug draw duration
	);

	if (!bHitSuccessful && GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Yellow, TEXT("No interactable hit."));
	}

	// check if it's a valid connections pawn
	AConnectionsPawnBase* HitPawn = Cast<AConnectionsPawnBase>(HitResult.GetActor());
	
	if (HitPawn && HitPawn != CurrentControlledPawn && !AvailableConnections.Contains(HitPawn))
	{
		AvailableConnections.AddUnique(HitPawn);
		++ConnectionPawnIndex;
	}

}

void AConnectionPlayerController::SwitchConnection(const FInputActionValue& Value)
{
	if (!CurrentControlledPawn)
	{
		UE_LOG(LogTemp, Error, TEXT("Move input received but CurrentControlledPawn is null on %s."), *GetName());
		return;
	}

	// Check target connection pawn
	// If valid, switch to it
	// unpossess current pawn
	// possess target pawn
	// set current pawn to target pawn
	// unload/destroy old pawn if necessary

	if (AvailableConnections.Num() <= 1 && GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Yellow, TEXT("No available connections to switch to."));
		return;
	}

	// Find a way to determine which available connection to switch to (for now just switch to the first one in the list that isn't the current pawn)
	CheckConnectionPawnIndex();
	TargetConnectionPawn = AvailableConnections[ConnectionPawnIndex];
	++ConnectionPawnIndex;

	// Unpossess current possessed pawn
	UnPossess();
	// Possess target pawn
	Possess(TargetConnectionPawn);
	// switch current and target pawn references
	AConnectionsPawnBase* TempCurrentPawn = CurrentControlledPawn;
	CurrentControlledPawn = TargetConnectionPawn;
	TargetConnectionPawn = nullptr; // Clear target after switching
	TargetConnectionPawn = TempCurrentPawn;
	TempCurrentPawn = nullptr; // Clear old pawn reference

	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Yellow, FString::Printf(TEXT("Switched connection to %s."), 
			*CurrentControlledPawn->GetName()));
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Yellow, FString::Printf(TEXT("Target connection is now %s."), 
			TargetConnectionPawn ? *TargetConnectionPawn->GetName() : TEXT("null")));
	}
}

void AConnectionPlayerController::CheckConnectionPawnIndex()
{
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, FString::Printf(TEXT("Index after incrememt = %d"), ConnectionPawnIndex));
	}
	
	if (ConnectionPawnIndex > AvailableConnections.Num() - 1)
	{
		ConnectionPawnIndex = 0;
	}

	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Emerald, FString::Printf(TEXT("Index after safety check = %d"), ConnectionPawnIndex));
	}

};
	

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