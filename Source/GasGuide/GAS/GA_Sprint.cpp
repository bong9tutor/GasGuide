// Copyright Epic Games, Inc. All Rights Reserved.

#include "GA_Sprint.h"
#include "AbilitySystemComponent.h"
#include "CharacterAttributeSet.h"
#include "GASGameplayEffectTypes.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"

UGA_Sprint::UGA_Sprint()
{
	// 어빌리티 기본 설정
	AbilityInputID = 2; // 예: 2번 입력에 바인딩
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::LocalPredicted;

	// 달리기는 토글 방식이 아닌 지속 방식
	bRetriggerInstancedAbility = false;
}

bool UGA_Sprint::CanActivateAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayTagContainer* SourceTags,
	const FGameplayTagContainer* TargetTags,
	OUT FGameplayTagContainer* OptionalRelevantTags) const
{
	if (!Super::CanActivateAbility(Handle, ActorInfo, SourceTags, TargetTags, OptionalRelevantTags))
	{
		return false;
	}

	// 스태미나가 충분한지 체크
	UAbilitySystemComponent* ASC = ActorInfo->AbilitySystemComponent.Get();
	if (!ASC)
	{
		return false;
	}

	const UCharacterAttributeSet* CharAttrSet = ASC->GetSet<UCharacterAttributeSet>();
	if (!CharAttrSet)
	{
		return false;
	}

	// 최소 스태미나 체크
	if (CharAttrSet->GetStamina() < MinStaminaToSprint)
	{
		return false;
	}

	return true;
}

void UGA_Sprint::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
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

	// 1. 스태미나 소모 GameplayEffect 적용 (무한 지속)
	FGameplayEffectSpecHandle StaminaCostSpec = UGASGameplayEffectTypes::CreateStaminaCostEffect(
		ASC, StaminaCostPerSecond, 0.f);

	if (StaminaCostSpec.IsValid())
	{
		StaminaCostEffectHandle = ASC->ApplyGameplayEffectSpecToSelf(*StaminaCostSpec.Data.Get());
	}

	// 2. 이동 속도 증가 GameplayEffect 적용 (무한 지속)
	FGameplayEffectSpecHandle SpeedBuffSpec = UGASGameplayEffectTypes::CreateMoveSpeedModifierEffect(
		ASC, SprintSpeedMultiplier, 0.f);

	if (SpeedBuffSpec.IsValid())
	{
		SpeedBuffEffectHandle = ASC->ApplyGameplayEffectSpecToSelf(*SpeedBuffSpec.Data.Get());
	}

	// 3. 스태미나 소진 감지를 위한 델리게이트 등록
	const UCharacterAttributeSet* CharAttrSet = ASC->GetSet<UCharacterAttributeSet>();
	if (CharAttrSet)
	{
		FGameplayAttribute StaminaAttribute = CharAttrSet->GetStaminaAttribute();

		// 속성 변경 델리게이트에 콜백 등록
		ASC->GetGameplayAttributeValueChangeDelegate(StaminaAttribute).AddUObject(
			this, &UGA_Sprint::OnStaminaDepleted);
	}

	// 서버에서 로그 출력
	if (HasAuthority())
	{
		UE_LOG(LogTemp, Log, TEXT("Sprint activated - Speed: %.1fx, Cost: %.1f/s"),
			SprintSpeedMultiplier, StaminaCostPerSecond);
	}
}

void UGA_Sprint::EndAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	bool bReplicateEndAbility,
	bool bWasCancelled)
{
	UAbilitySystemComponent* ASC = GetAbilitySystemComponentFromActorInfo();
	if (ASC)
	{
		// 적용된 GameplayEffect 제거
		if (StaminaCostEffectHandle.IsValid())
		{
			ASC->RemoveActiveGameplayEffect(StaminaCostEffectHandle);
		}

		if (SpeedBuffEffectHandle.IsValid())
		{
			ASC->RemoveActiveGameplayEffect(SpeedBuffEffectHandle);
		}

		// 델리게이트 해제
		const UCharacterAttributeSet* CharAttrSet = ASC->GetSet<UCharacterAttributeSet>();
		if (CharAttrSet)
		{
			FGameplayAttribute StaminaAttribute = CharAttrSet->GetStaminaAttribute();
			ASC->GetGameplayAttributeValueChangeDelegate(StaminaAttribute).RemoveAll(this);
		}
	}

	// 서버에서 로그 출력
	if (HasAuthority())
	{
		UE_LOG(LogTemp, Log, TEXT("Sprint ended - Cancelled: %s"), bWasCancelled ? TEXT("Yes") : TEXT("No"));
	}

	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

void UGA_Sprint::OnStaminaDepleted(const FOnAttributeChangeData& Data)
{
	// 스태미나가 0 이하로 떨어지면 달리기 종료
	if (Data.NewValue <= 0.f)
	{
		CancelAbility(GetCurrentAbilitySpecHandle(), GetCurrentActorInfo(), GetCurrentActivationInfo(), true);
	}
}
