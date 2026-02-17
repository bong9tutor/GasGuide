// Copyright Epic Games, Inc. All Rights Reserved.

#include "ShooterPlayerCharacter.h"
#include "ShooterAbilitySystemComponent.h"
#include "GA_Sprint.h"
#include "GA_Jump.h"
#include "GA_Shoot.h"
#include "GA_Reload.h"
#include "GA_Aim.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"

AShooterPlayerCharacter::AShooterPlayerCharacter()
{
	// SpringArm 생성
	SpringArmComponent = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArmComponent"));
	SpringArmComponent->SetupAttachment(RootComponent);
	SpringArmComponent->TargetArmLength = 300.f;
	SpringArmComponent->bUsePawnControlRotation = true;
	SpringArmComponent->SocketOffset = FVector(0.f, 50.f, 70.f);

	// Camera 생성
	CameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("CameraComponent"));
	CameraComponent->SetupAttachment(SpringArmComponent, USpringArmComponent::SocketName);
	CameraComponent->bUsePawnControlRotation = false;

	// 캐릭터 회전 설정
	bUseControllerRotationYaw = false;
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.f, 500.f, 0.f);
}

void AShooterPlayerCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	// Enhanced Input 설정 (로컬 플레이어만)
	if (APlayerController* PC = Cast<APlayerController>(NewController))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
		{
			if (DefaultMappingContext)
			{
				Subsystem->AddMappingContext(DefaultMappingContext, 0);
			}
		}
	}
}

void AShooterPlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	// Enhanced Input 바인딩
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		// 이동
		if (MoveAction)
		{
			EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AShooterPlayerCharacter::Move);
		}

		// 시점
		if (LookAction)
		{
			EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AShooterPlayerCharacter::Look);
		}

		// 점프
		if (JumpAction)
		{
			EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &AShooterPlayerCharacter::JumpPressed);
			EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &AShooterPlayerCharacter::JumpReleased);
		}

		// 달리기
		if (SprintAction)
		{
			EnhancedInputComponent->BindAction(SprintAction, ETriggerEvent::Started, this, &AShooterPlayerCharacter::SprintPressed);
			EnhancedInputComponent->BindAction(SprintAction, ETriggerEvent::Completed, this, &AShooterPlayerCharacter::SprintReleased);
		}

		// 사격
		if (ShootAction)
		{
			EnhancedInputComponent->BindAction(ShootAction, ETriggerEvent::Started, this, &AShooterPlayerCharacter::ShootPressed);
		}

		// 조준
		if (AimAction)
		{
			EnhancedInputComponent->BindAction(AimAction, ETriggerEvent::Started, this, &AShooterPlayerCharacter::AimPressed);
			EnhancedInputComponent->BindAction(AimAction, ETriggerEvent::Completed, this, &AShooterPlayerCharacter::AimReleased);
		}

		// 재장전
		if (ReloadAction)
		{
			EnhancedInputComponent->BindAction(ReloadAction, ETriggerEvent::Started, this, &AShooterPlayerCharacter::ReloadPressed);
		}
	}
}

void AShooterPlayerCharacter::Move(const FInputActionValue& Value)
{
	// 이동 입력 처리
	const FVector2D MovementVector = Value.Get<FVector2D>();

	if (Controller)
	{
		// 카메라 기준 전후좌우 이동
		const FRotator Rotation = Controller->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

		AddMovementInput(ForwardDirection, MovementVector.Y);
		AddMovementInput(RightDirection, MovementVector.X);
	}
}

void AShooterPlayerCharacter::Look(const FInputActionValue& Value)
{
	// 시점 회전 입력 처리
	const FVector2D LookAxisVector = Value.Get<FVector2D>();

	if (Controller)
	{
		AddControllerYawInput(LookAxisVector.X);
		AddControllerPitchInput(LookAxisVector.Y);
	}
}

void AShooterPlayerCharacter::JumpPressed()
{
	// Jump 어빌리티 활성화
	if (AbilitySystemComponent)
	{
		// GA_Jump 어빌리티를 찾아서 활성화
		AbilitySystemComponent->TryActivateAbilityByClass(UGA_Jump::StaticClass());
	}
}

void AShooterPlayerCharacter::JumpReleased()
{
	// 점프 키를 떼면 어빌리티에 InputReleased 전달
	// GA_Jump에서 처리
}

void AShooterPlayerCharacter::SprintPressed()
{
	// Sprint 어빌리티 활성화
	if (AbilitySystemComponent)
	{
		AbilitySystemComponent->TryActivateAbilityByClass(UGA_Sprint::StaticClass());
	}
}

void AShooterPlayerCharacter::SprintReleased()
{
	// Sprint 어빌리티 취소
	if (AbilitySystemComponent)
	{
		// 활성화된 Sprint 어빌리티 찾아서 취소
		for (FGameplayAbilitySpec& Spec : AbilitySystemComponent->GetActivatableAbilities())
		{
			if (Spec.Ability && Spec.Ability->IsA(UGA_Sprint::StaticClass()))
			{
				if (Spec.IsActive())
				{
					AbilitySystemComponent->CancelAbilityHandle(Spec.Handle);
				}
				break;
			}
		}
	}
}

void AShooterPlayerCharacter::ShootPressed()
{
	// Shoot 어빌리티 활성화
	if (AbilitySystemComponent)
	{
		AbilitySystemComponent->TryActivateAbilityByClass(UGA_Shoot::StaticClass());
	}
}

void AShooterPlayerCharacter::AimPressed()
{
	// Aim 어빌리티 활성화
	if (AbilitySystemComponent)
	{
		AbilitySystemComponent->TryActivateAbilityByClass(UGA_Aim::StaticClass());
	}
}

void AShooterPlayerCharacter::AimReleased()
{
	// Aim 어빌리티 취소
	if (AbilitySystemComponent)
	{
		for (FGameplayAbilitySpec& Spec : AbilitySystemComponent->GetActivatableAbilities())
		{
			if (Spec.Ability && Spec.Ability->IsA(UGA_Aim::StaticClass()))
			{
				if (Spec.IsActive())
				{
					AbilitySystemComponent->CancelAbilityHandle(Spec.Handle);
				}
				break;
			}
		}
	}
}

void AShooterPlayerCharacter::ReloadPressed()
{
	// Reload 어빌리티 활성화
	if (AbilitySystemComponent)
	{
		AbilitySystemComponent->TryActivateAbilityByClass(UGA_Reload::StaticClass());
	}
}
