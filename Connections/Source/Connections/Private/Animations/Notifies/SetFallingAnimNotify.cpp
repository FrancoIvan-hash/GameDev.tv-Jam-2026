// Fill out your copyright notice in the Description page of Project Settings.


#include "Animations/Notifies/SetFallingAnimNotify.h"
#include "Animations/Humanoid/ConnectionDefaultAnimInstance.h"
#include "Characters/ConnectionsPawnBase.h"

void USetFallingAnimNotify::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
	Super::Notify(MeshComp, Animation, EventReference);

	if (UConnectionDefaultAnimInstance* AnimInstance = Cast<UConnectionDefaultAnimInstance>(MeshComp->GetAnimInstance()))
	{
		AnimInstance->OwningPawn->SetIsFalling(false);
	}
}
