// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "ConnectionsPawnBase.generated.h"

UCLASS()
class CONNECTIONS_API AConnectionsPawnBase : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AConnectionsPawnBase();

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	// Unique ability function to be implemented by derived classes
	UFUNCTION(BlueprintCallable, Category = "Connection")
	virtual void PerformUniqueAbility();

	// Movement-related members
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Movement)
	float MoveSpeed{ 600.0f };

	//UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Movement)
	//float WalkSpeed{ 300.0f };

	// GETTERS AND SETTERS
	UFUNCTION(BlueprintCallable, Category = Movement)
	inline bool IsFalling() const { return bIsFalling; }

	UFUNCTION(BlueprintCallable, Category = Movement)
	inline bool IsJumping() const { return bIsJumping; }

	UFUNCTION(BlueprintCallable, Category = Movement)
	void SetIsFalling(bool bNewIsFalling);

	UFUNCTION(BlueprintCallable, Category = Movement)
	void SetIsJumping(bool bNewIsJumping);

	UFUNCTION(BlueprintCallable, Category = Movement)
	void SetCanJump(bool bNewCanJump);

	UFUNCTION(BlueprintCallable, Category = Movement)
	inline bool CanPawnJump() const { return bCanJump; }

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	// Components
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<class UCameraComponent> CameraComponent{ nullptr };

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<class USpringArmComponent> SpringArmComponent{ nullptr };

private:
	UPROPERTY(VisibleAnywhere, Category = Movement)
	bool bIsFalling{ false };

	UPROPERTY(VisibleAnywhere, Category = Movement)
	bool bIsJumping{ false };

	UPROPERTY(EditAnywhere, Category = Movement)
	bool bCanJump{ false };
	

};
