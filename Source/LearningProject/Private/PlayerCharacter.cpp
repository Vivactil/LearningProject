// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerCharacter.h"

#include "Enemy.h"

APlayerCharacter::APlayerCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArm->SetupAttachment(RootComponent);

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SpringArm, USpringArmComponent::SocketName);

	AttackCollisionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("AttackCollisionBox"));
	AttackCollisionBox->SetupAttachment(RootComponent);
}

void APlayerCharacter::BeginPlay()
{
	Super::BeginPlay();

	//添加输入上下文映射
	if (APlayerController* PlayerController = Cast<APlayerController>(Controller))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<
			UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(InputMappingContext, 0);
		}
	}

	OnAttackAnimationOverrideEnd.BindUObject(this, &APlayerCharacter::OnAttackOverrideAnimEnd);
	OnParryAnimationOverrideEnd.BindUObject(this, &APlayerCharacter::OnParryOverrideAnimEnd);

	AttackCollisionBox->OnComponentBeginOverlap.AddDynamic(this, &APlayerCharacter::AttackBoxOverlapBegin);
	EnableAttackCollisionBox(false);
}

void APlayerCharacter::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
}

void APlayerCharacter::SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	//初始化输入绑定
	if (UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(PlayerInputComponent))
	{
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &APlayerCharacter::Move);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &APlayerCharacter::JumpStarted);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &APlayerCharacter::JumpEnded);
		EnhancedInputComponent->BindAction(ParryAction, ETriggerEvent::Triggered, this, &APlayerCharacter::Parry);
		EnhancedInputComponent->BindAction(AttackAction, ETriggerEvent::Triggered, this, &APlayerCharacter::Attack);
	}
}

void APlayerCharacter::Move(const FInputActionValue& Value)
{
	float moveActionValue = Value.Get<float>();
	if (bIsAlive && bCanMove)
	{
		FVector direction = FVector(1.0f, 0.0f, 0.0f);
		AddMovementInput(direction, moveActionValue);
		UpdateDirection(moveActionValue);
	}
}

void APlayerCharacter::JumpStarted(const FInputActionValue& Value)
{
	if (bIsAlive && bCanMove)
	{
		Jump();
	}
}

void APlayerCharacter::JumpEnded(const FInputActionValue& Value)
{
	StopJumping();
}

void APlayerCharacter::Parry(const FInputActionValue& Value)
{
	if (bCanAttack && bCanMove)
	{
		bCanAttack = false;
		bCanMove = false;

		GetAnimInstance()->PlayAnimationOverride(ParryAnimSequence, FName("DefaultSlot"), 1.0f, 0.0f,
		                                         OnParryAnimationOverrideEnd);
	}
}

void APlayerCharacter::Attack(const FInputActionValue& Value)
{
	if (bCanAttack && bCanMove)
	{
		bCanAttack = false;
		bCanMove = false;
		
		//EnableAttackCollisionBox(true);
		GetAnimInstance()->PlayAnimationOverride(AttackAnimSequence, FName("DefaultSlot"), 1.0f, 0.0f,
		                                         OnAttackAnimationOverrideEnd);
	}
}

void APlayerCharacter::OnAttackOverrideAnimEnd(bool bCompleted)
{
	bCanAttack = true;
	bCanMove = true;

	//EnableAttackCollisionBox(false);
}

void APlayerCharacter::OnParryOverrideAnimEnd(bool bCompleted)
{
	bCanAttack = true;
	bCanMove = true;
}

void APlayerCharacter::AttackBoxOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
                                             UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
                                             const FHitResult& SweepResult)
{
	if (AEnemy* enemy = Cast<AEnemy>(OtherActor))
	{
		if (OtherComp == enemy->PlayerDetectorSphere)
		{
			return;
		}
		//TODO:编写造成伤害的代码
		GEngine->AddOnScreenDebugMessage(-1, 10.0f, FColor::White, enemy->GetName());
	}
}

void APlayerCharacter::EnableAttackCollisionBox(bool bEnabled)
{
	if (bEnabled)
	{
		AttackCollisionBox->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
		AttackCollisionBox->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	}
	else
	{
		AttackCollisionBox->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		AttackCollisionBox->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	}
}

void APlayerCharacter::UpdateDirection(float MoveDirection)
{
	FRotator currentDirection = Controller->GetControlRotation();
	if (MoveDirection < 0.0f)
	{
		if (currentDirection.Yaw != 180.0f)
		{
			Controller->SetControlRotation(FRotator(currentDirection.Pitch, 180.0f, currentDirection.Roll));
		}
	}
	else if (MoveDirection > 0.0f)
	{
		if (currentDirection.Yaw != 0.0f)
		{
			Controller->SetControlRotation(FRotator(currentDirection.Pitch, 0.0f, currentDirection.Roll));
		}
	}
}
