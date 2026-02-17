// Copyright Epic Games, Inc. All Rights Reserved.

#include "GA_Aim.h"
#include "AbilitySystemComponent.h"
#include "GASGameplayEffectTypes.h"
#include "GameFramework/Character.h"
#include "Camera/CameraComponent.h"
#include "Kismet/KismetMathLibrary.h"

UGA_Aim::UGA_Aim()
{
	AbilityInputID = 5; // 예: 5번 입력에 바인딩 (마우스 우클릭)
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::LocalPredicted;

	CurrentFOV = NormalFOV;
	TargetFOV = NormalFOV;
}

void UGA_Aim::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	if (!CommitAbility(Handle, ActorInfo, ActivationInfo))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	UAbilitySystemComponent* ASC = GetAbilitySystemComponentFromActorInfo();
	if (!ASC)
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	// 1. 이동 속도 감소 GameplayEffect 적용
	FGameplayEffectSpecHandle SpeedDebuffSpec = UGASGameplayEffectTypes::CreateMoveSpeedModifierEffect(
		ASC, AimSpeedMultiplier, 0.f);

	if (SpeedDebuffSpec.IsValid())
	{
		SpeedDebuffEffectHandle = ASC->ApplyGameplayEffectSpecToSelf(*SpeedDebuffSpec.Data.Get());
	}

	// 2. FOV 타겟 설정 (줌인)
	TargetFOV = AimFOV;

	// 3. 카메라 FOV 즉시 설정 (로컬 클라이언트만)
	if (IsLocallyControlled())
	{
		ACharacter* Character = GetCharacterFromActorInfo();
		if (Character)
		{
			UCameraComponent* Camera = Character->FindComponentByClass<UCameraComponent>();
			if (Camera)
			{
				CurrentFOV = Camera->FieldOfView;
			}
		}
	}

	// 서버에서 로그 출력
	if (HasAuthority())
	{
		UE_LOG(LogTemp, Log, TEXT("Aim activated - FOV: %.1f, Speed: %.1fx"),
			AimFOV, AimSpeedMultiplier);
	}
}

void UGA_Aim::EndAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	bool bReplicateEndAbility,
	bool bWasCancelled)
{
	UAbilitySystemComponent* ASC = GetAbilitySystemComponentFromActorInfo();
	if (ASC)
	{
		// 적용된 GameplayEffect 제거
		if (SpeedDebuffEffectHandle.IsValid())
		{
			ASC->RemoveActiveGameplayEffect(SpeedDebuffEffectHandle);
		}
	}

	// FOV 원래대로 복원 (로컬 클라이언트만)
	TargetFOV = NormalFOV;

	if (IsLocallyControlled())
	{
		ACharacter* Character = GetCharacterFromActorInfo();
		if (Character)
		{
			UCameraComponent* Camera = Character->FindComponentByClass<UCameraComponent>();
			if (Camera)
			{
				// 즉시 복원 (또는 Tick에서 보간)
				Camera->SetFieldOfView(NormalFOV);
			}
		}
	}

	// 서버에서 로그 출력
	if (HasAuthority())
	{
		UE_LOG(LogTemp, Log, TEXT("Aim ended"));
	}

	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

void UGA_Aim::UpdateFOV(float DeltaTime)
{
	// 로컬 클라이언트만 FOV 업데이트
	if (!IsLocallyControlled())
	{
		return;
	}

	ACharacter* Character = GetCharacterFromActorInfo();
	if (!Character)
	{
		return;
	}

	UCameraComponent* Camera = Character->FindComponentByClass<UCameraComponent>();
	if (!Camera)
	{
		return;
	}

	// FOV를 타겟 값으로 보간
	CurrentFOV = FMath::FInterpTo(CurrentFOV, TargetFOV, DeltaTime, FOVInterpSpeed);
	Camera->SetFieldOfView(CurrentFOV);
}
