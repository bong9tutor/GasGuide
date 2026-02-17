// Copyright Epic Games, Inc. All Rights Reserved.

#include "ShooterAbilitySystemComponent.h"
#include "ShooterGameplayAbility.h"
#include "CharacterAttributeSet.h"
#include "AmmoAttributeSet.h"

UShooterAbilitySystemComponent::UShooterAbilitySystemComponent()
{
	// 기본 설정
	SetIsReplicated(true);
	ReplicationMode = EGameplayEffectReplicationMode::Mixed;
}

FGameplayAbilitySpecHandle UShooterAbilitySystemComponent::GiveAbility(
	TSubclassOf<UShooterGameplayAbility> AbilityClass,
	int32 Level,
	int32 InputID)
{
	if (!IsOwnerActorAuthoritative() || !AbilityClass)
	{
		return FGameplayAbilitySpecHandle();
	}

	// 어빌리티 스펙 생성
	FGameplayAbilitySpec AbilitySpec(AbilityClass, Level, InputID, GetOwnerActor());

	// 어빌리티 부여
	FGameplayAbilitySpecHandle Handle = GiveAbilityAndActivateOnce(AbilitySpec);

	return Handle;
}

void UShooterAbilitySystemComponent::GiveAbilities(
	const TArray<TSubclassOf<UShooterGameplayAbility>>& AbilityClasses,
	int32 Level)
{
	if (!IsOwnerActorAuthoritative())
	{
		return;
	}

	for (TSubclassOf<UShooterGameplayAbility> AbilityClass : AbilityClasses)
	{
		if (AbilityClass)
		{
			// 어빌리티의 InputID 가져오기
			int32 InputID = -1;
			if (AbilityClass.GetDefaultObject())
			{
				InputID = AbilityClass.GetDefaultObject()->AbilityInputID;
			}

			GiveAbility(AbilityClass, Level, InputID);
		}
	}
}

void UShooterAbilitySystemComponent::RemoveAbility(FGameplayAbilitySpecHandle Handle)
{
	if (!IsOwnerActorAuthoritative())
	{
		return;
	}

	if (Handle.IsValid())
	{
		ClearAbility(Handle);
	}
}

void UShooterAbilitySystemComponent::RemoveAllAbilities()
{
	if (!IsOwnerActorAuthoritative())
	{
		return;
	}

	// 모든 어빌리티 제거
	TArray<FGameplayAbilitySpecHandle> AbilitiesToRemove;
	for (const FGameplayAbilitySpec& AbilitySpec : GetActivatableAbilities())
	{
		AbilitiesToRemove.Add(AbilitySpec.Handle);
	}

	for (const FGameplayAbilitySpecHandle& Handle : AbilitiesToRemove)
	{
		ClearAbility(Handle);
	}
}

bool UShooterAbilitySystemComponent::TryActivateAbilityByClass(
	TSubclassOf<UShooterGameplayAbility> AbilityClass)
{
	if (!AbilityClass)
	{
		return false;
	}

	// 해당 클래스의 어빌리티 찾기
	for (const FGameplayAbilitySpec& AbilitySpec : GetActivatableAbilities())
	{
		if (AbilitySpec.Ability && AbilitySpec.Ability->GetClass() == AbilityClass)
		{
			return TryActivateAbility(AbilitySpec.Handle);
		}
	}

	return false;
}

FActiveGameplayEffectHandle UShooterAbilitySystemComponent::ApplyGameplayEffectToSelf(
	TSubclassOf<UGameplayEffect> EffectClass,
	float Level)
{
	if (!EffectClass)
	{
		return FActiveGameplayEffectHandle();
	}

	// GameplayEffectSpec 생성
	FGameplayEffectContextHandle EffectContext = MakeEffectContext();
	EffectContext.AddSourceObject(GetOwnerActor());

	FGameplayEffectSpecHandle SpecHandle = MakeOutgoingSpec(EffectClass, Level, EffectContext);
	if (SpecHandle.IsValid())
	{
		return ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
	}

	return FActiveGameplayEffectHandle();
}

FActiveGameplayEffectHandle UShooterAbilitySystemComponent::ApplyGameplayEffectToTarget(
	TSubclassOf<UGameplayEffect> EffectClass,
	UAbilitySystemComponent* Target,
	float Level)
{
	if (!EffectClass || !Target)
	{
		return FActiveGameplayEffectHandle();
	}

	// GameplayEffectSpec 생성
	FGameplayEffectContextHandle EffectContext = MakeEffectContext();
	EffectContext.AddSourceObject(GetOwnerActor());

	FGameplayEffectSpecHandle SpecHandle = MakeOutgoingSpec(EffectClass, Level, EffectContext);
	if (SpecHandle.IsValid())
	{
		return ApplyGameplayEffectSpecToTarget(*SpecHandle.Data.Get(), Target);
	}

	return FActiveGameplayEffectHandle();
}

void UShooterAbilitySystemComponent::RemoveGameplayEffect(FActiveGameplayEffectHandle Handle)
{
	if (Handle.IsValid())
	{
		RemoveActiveGameplayEffect(Handle);
	}
}

float UShooterAbilitySystemComponent::GetAttributeValue(FGameplayAttribute Attribute, bool& bFound) const
{
	if (!Attribute.IsValid())
	{
		bFound = false;
		return 0.f;
	}

	bFound = true;
	return GetNumericAttribute(Attribute);
}

void UShooterAbilitySystemComponent::SetAttributeValue(FGameplayAttribute Attribute, float NewValue)
{
	if (!Attribute.IsValid())
	{
		return;
	}

	SetNumericAttributeBase(Attribute, NewValue);
}

void UShooterAbilitySystemComponent::OnAttributeChangedInternal(const FOnAttributeChangeData& Data)
{
	// 속성별로 델리게이트 브로드캐스트
	if (Data.Attribute == UCharacterAttributeSet::GetHealthAttribute())
	{
		HealthChangedDelegate.Broadcast(Data.Attribute, Data.NewValue, Data.OldValue);
	}
	else if (Data.Attribute == UCharacterAttributeSet::GetStaminaAttribute())
	{
		StaminaChangedDelegate.Broadcast(Data.Attribute, Data.NewValue, Data.OldValue);
	}
	else if (Data.Attribute == UAmmoAttributeSet::GetCurrentAmmoAttribute())
	{
		AmmoChangedDelegate.Broadcast(Data.Attribute, Data.NewValue, Data.OldValue);
	}
}

void UShooterAbilitySystemComponent::InitializeAttributeChangeCallbacks()
{
	if (bAttributeCallbacksInitialized)
	{
		return;
	}

	// CharacterAttributeSet 콜백
	const UCharacterAttributeSet* CharAttrSet = GetSet<UCharacterAttributeSet>();
	if (CharAttrSet)
	{
		GetGameplayAttributeValueChangeDelegate(CharAttrSet->GetHealthAttribute()).AddUObject(
			this, &UShooterAbilitySystemComponent::OnAttributeChangedInternal);

		GetGameplayAttributeValueChangeDelegate(CharAttrSet->GetStaminaAttribute()).AddUObject(
			this, &UShooterAbilitySystemComponent::OnAttributeChangedInternal);
	}

	// AmmoAttributeSet 콜백
	const UAmmoAttributeSet* AmmoAttrSet = GetSet<UAmmoAttributeSet>();
	if (AmmoAttrSet)
	{
		GetGameplayAttributeValueChangeDelegate(AmmoAttrSet->GetCurrentAmmoAttribute()).AddUObject(
			this, &UShooterAbilitySystemComponent::OnAttributeChangedInternal);
	}

	bAttributeCallbacksInitialized = true;
}
