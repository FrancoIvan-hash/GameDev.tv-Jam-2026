// Fill out your copyright notice in the Description page of Project Settings.


#include "Animations/Humanoid/ConnectionDefaultAnimInstance.h"
#include "Characters/ConnectionsPawnBase.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/KismetMathLibrary.h"

void UConnectionDefaultAnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();

	OwningPawn = Cast<AConnectionsPawnBase>(TryGetPawnOwner());

	if (!OwningPawn)
	{
		UE_LOG(LogTemp, Warning, TEXT("OwningPawn is null in %s."), *GetName());
		return;
	}

	CharacterMovementComponent = OwningPawn->GetCharacterMovement();
}

void UConnectionDefaultAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);

	if (!OwningPawn || !CharacterMovementComponent)
	{
		UE_LOG(LogTemp, Error, TEXT("OwningPawn or CharacterMovementComponent is null in %s."), *GetName());
		return;
	}

	GroundSpeed = UKismetMathLibrary::VSizeXY(CharacterMovementComponent->Velocity);
	bIsFalling = OwningPawn->GetCharacterMovement()->IsFalling();
	//bIsJumping = OwningPawn->IsJumping();

}
