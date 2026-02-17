// Copyright Epic Games, Inc. All Rights Reserved.

#include "ShooterGameplayAbility.h"
#include "AbilitySystemComponent.h"
#include "GameFramework/Character.h"

UShooterGameplayAbility::UShooterGameplayAbility()
{
	// 기본 설정
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::LocalPredicted;

	// 기본적으로 입력으로 활성화
	bActivateOnInput = true;
	bActivateOnGranted = false;
}

bool UShooterGameplayAbility::CanActivateAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayTagContainer* SourceTags,
	const FGameplayTagContainer* TargetTags,
	OUT FGameplayTagContainer* OptionalRelevantTags) const
{
	// 부모 클래스의 기본 체크 수행
	// - 쿨다운 체크
	// - 코스트 체크
	// - 블로킹 태그 체크
	// - Required/Blocking 태그 체크
	if (!Super::CanActivateAbility(Handle, ActorInfo, SourceTags, TargetTags, OptionalRelevantTags))
	{
		return false;
	}

	// 추가적인 커스텀 체크는 여기에 작성
	// 예: 캐릭터 상태, 특정 조건 등

	return true;
}

void UShooterGameplayAbility::OnAvatarSet(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec)
{
	Super::OnAvatarSet(ActorInfo, Spec);

	// bActivateOnGranted가 true면 자동으로 활성화
	if (bActivateOnGranted)
	{
		ActorInfo->AbilitySystemComponent->TryActivateAbility(Spec.Handle, false);
	}
}

ACharacter* UShooterGameplayAbility::GetCharacterFromActorInfo() const
{
	if (!CurrentActorInfo)
	{
		return nullptr;
	}

	return Cast<ACharacter>(CurrentActorInfo->AvatarActor.Get());
}

UAbilitySystemComponent* UShooterGameplayAbility::GetAbilitySystemComponentFromActorInfo() const
{
	if (!CurrentActorInfo)
	{
		return nullptr;
	}

	return CurrentActorInfo->AbilitySystemComponent.Get();
}

float UShooterGameplayAbility::GetAttributeValue(FGameplayAttribute Attribute, bool& bSuccessfullyFoundAttribute) const
{
	UAbilitySystemComponent* ASC = GetAbilitySystemComponentFromActorInfo();
	if (!ASC)
	{
		bSuccessfullyFoundAttribute = false;
		return 0.f;
	}

	bSuccessfullyFoundAttribute = true;
	return ASC->GetNumericAttribute(Attribute);
}

bool UShooterGameplayAbility::IsLocallyControlled() const
{
	if (!CurrentActorInfo)
	{
		return false;
	}

	return CurrentActorInfo->IsLocallyControlled();
}

bool UShooterGameplayAbility::HasAuthority() const
{
	if (!CurrentActorInfo)
	{
		return false;
	}

	return CurrentActorInfo->IsNetAuthority();
}
