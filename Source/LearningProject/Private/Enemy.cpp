// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy.h"

AEnemy::AEnemy()
{
	PrimaryActorTick.bCanEverTick = true;

	PlayerDetectorSphere = CreateDefaultSubobject<USphereComponent>(TEXT("PlayerDetectorSphere"));
	PlayerDetectorSphere->SetupAttachment(RootComponent);
}

void AEnemy::BeginPlay()
{
	Super::BeginPlay();
	PlayerDetectorSphere->OnComponentBeginOverlap.AddDynamic(this, &AEnemy::DetectorOverLapBegin);
	PlayerDetectorSphere->OnComponentEndOverlap.AddDynamic(this, &AEnemy::DetectorOverLapEnd);
}

void AEnemy::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (bIsAlive && FollowTarget)
	{
		float moveDirection = (FollowTarget->GetActorLocation().X - GetActorLocation().X) > 0.0f ? 1.0f : -1.0f;
		if (bCanMove && ShouldMoveToTarget())
		{
			FVector worldDirection = FVector(1.0f, 0.0f, 0.0f);
			AddMovementInput(worldDirection, moveDirection);
		}
		else
		{
			//TODO:编写攻击逻辑
		}
	}
}

void AEnemy::DetectorOverLapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
                                  UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
                                  const FHitResult& SweepResult)
{
	if (APlayerCharacter* Player = Cast<APlayerCharacter>(OtherActor))
	{
		FollowTarget = Player;
	}
}

void AEnemy::DetectorOverLapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
                                UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (APlayerCharacter* Player = Cast<APlayerCharacter>(OtherActor))
	{
		FollowTarget = nullptr;
	}
}

bool AEnemy::ShouldMoveToTarget()
{
	bool bResult = true;
	if (FollowTarget)
	{
		float distanceToTarget = abs(FollowTarget->GetActorLocation().X - GetActorLocation().X);
		bResult = distanceToTarget > StopDistanceToTarget;
	}
	return bResult;
}
