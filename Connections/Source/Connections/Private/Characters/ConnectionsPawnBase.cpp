// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/ConnectionsPawnBase.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

// Sets default values
AConnectionsPawnBase::AConnectionsPawnBase()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	// Setup components
	SpringArmComponent = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArmComponent->SetupAttachment(RootComponent);
	SpringArmComponent->TargetArmLength = 300.f; // Adjust as needed
	SpringArmComponent->bUsePawnControlRotation = true; // Rotate the arm based on the controller

	CameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	CameraComponent->SetupAttachment(SpringArmComponent);

	GetCharacterMovement()->bOrientRotationToMovement = true; // Rotate character to moving direction

	AutoPossessPlayer = EAutoReceiveInput::Player0; // Automatically possess this pawn with the first player controller

}

// Called when the game starts or when spawned
void AConnectionsPawnBase::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called to bind functionality to input
void AConnectionsPawnBase::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

void AConnectionsPawnBase::PerformUniqueAbility()
{
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, FString::Printf(TEXT("Performing unique ability from %s!"), *GetName()));
	}
}

