// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PaperZDCharacter.h"

#include"Components/SphereComponent.h"
#include "PlayerCharacter.h"

#include "Enemy.generated.h"

/**
 * 
 */
UCLASS()
class AEnemy : public APaperZDCharacter
{
	GENERATED_BODY()

public:
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	USphereComponent* PlayerDetectorSphere;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	APlayerCharacter* FollowTarget;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	float StopDistanceToTarget = 70.0f;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	bool bIsAlive = true;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	bool bCanMove = true;

	AEnemy();
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UFUNCTION()
	void DetectorOverLapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	                          UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
	                          const FHitResult& SweepResult);
	UFUNCTION()
	void DetectorOverLapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	                        UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
	
	bool ShouldMoveToTarget();
	void UpdateDirection(float MoveDirection);
};
