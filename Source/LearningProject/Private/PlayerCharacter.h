// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PaperZDCharacter.h"

#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"

#include"EnhancedInputComponent.h"
#include"EnhancedInputSubsystems.h"
#include"Components/InputComponent.h"
#include"InputAction.h"
#include"Gameframework/Controller.h"

#include "PaperZDAnimInstance.h"

#include "Components/BoxComponent.h"

#include "PlayerCharacter.generated.h"

/**
 * 
 */
UCLASS()
class LEARNINGPROJECT_API APlayerCharacter : public APaperZDCharacter
{
	GENERATED_BODY()

public:
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	USpringArmComponent* SpringArm;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	UCameraComponent* Camera;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	UBoxComponent* AttackCollisionBox;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	UInputMappingContext* InputMappingContext;
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	UInputAction* MoveAction;
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	UInputAction* JumpAction;
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	UInputAction* AttackAction;
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	UInputAction* ParryAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	UPaperZDAnimSequence* AttackAnimSequence;
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	UPaperZDAnimSequence* ParryAnimSequence;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	bool bIsAlive = true;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	bool bCanMove = true;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	bool bCanAttack = true;

	FZDOnAnimationOverrideEndSignature OnAttackAnimationOverrideEnd;
	FZDOnAnimationOverrideEndSignature OnParryAnimationOverrideEnd;


	APlayerCharacter();
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	void Move(const FInputActionValue& Value);
	void JumpStarted(const FInputActionValue& Value);
	void JumpEnded(const FInputActionValue& Value);
	void Parry(const FInputActionValue& Value);
	void Attack(const FInputActionValue& Value);

	void UpdateDirection(float MoveDirection);
	void OnAttackOverrideAnimEnd(bool bCompleted);
	void OnParryOverrideAnimEnd(bool bCompleted);

	UFUNCTION()
	void AttackBoxOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	                           UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
	                           const FHitResult& SweepResult);
	UFUNCTION(BlueprintCallable)
	void EnableAttackCollisionBox(bool bEnabled);
};
