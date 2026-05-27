// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/ConnectionsPawnBase.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/CapsuleComponent.h"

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
	SpringArmComponent->bEnableCameraLag = true; // Enable camera lag for smoother movement

	CameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	CameraComponent->SetupAttachment(SpringArmComponent);

	GetCharacterMovement()->bOrientRotationToMovement = true; // Rotate character to moving direction
	GetCharacterMovement()->RotationRate = FRotator(0.f, 720.f, 0.f); // Adjust rotation speed as needed
	GetCharacterMovement()->MaxWalkSpeed = MoveSpeed; // Set the default movement speed

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	// Block interact channel response (ECC_GameTraceChannel1)
	GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECollisionResponse::ECR_Block);
	GetCapsuleComponent()->SetCollisionObjectType(ECC_GameTraceChannel1);
	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	GetCapsuleComponent()->SetGenerateOverlapEvents(true);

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
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, FString::Printf(TEXT("Performing unique ability from %s!"), *GetName()));
	}
}

void AConnectionsPawnBase::SetIsFalling(bool bNewIsFalling)
{
	bIsFalling = bNewIsFalling;
}

void AConnectionsPawnBase::SetIsJumping(bool bNewIsJumping)
{
	bIsJumping = bNewIsJumping;
}

void AConnectionsPawnBase::SetCanJump(bool bNewCanJump)
{
	bCanJump = bNewCanJump;
}

