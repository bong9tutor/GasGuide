// Copyright Epic Games, Inc. All Rights Reserved.

#include "GASGameplayEffectTypes.h"
#include "CharacterAttributeSet.h"
#include "CombatAttributeSet.h"
#include "AmmoAttributeSet.h"
#include "AbilitySystemComponent.h"

FGameplayEffectSpecHandle UGASGameplayEffectTypes::CreateInstantDamageEffect(
	UAbilitySystemComponent* SourceASC,
	float DamageAmount)
{
	if (!SourceASC)
	{
		return FGameplayEffectSpecHandle();
	}

	// Instant 타입의 GameplayEffect 생성
	UGameplayEffect* DamageEffect = CreateGameplayEffect(EGameplayEffectDurationType::Instant);

	// Damage 메타 속성에 값을 설정
	const int32 Idx = DamageEffect->Modifiers.Num();
	DamageEffect->Modifiers.SetNum(Idx + 1);

	FGameplayModifierInfo& DamageModifier = DamageEffect->Modifiers[Idx];
	DamageModifier.ModifierMagnitude = FScalableFloat(DamageAmount);
	DamageModifier.ModifierOp = EGameplayModOp::Additive;
	DamageModifier.Attribute = UCombatAttributeSet::GetDamageAttribute();

	// GameplayEffectSpec 생성 및 반환
	FGameplayEffectContextHandle EffectContext = SourceASC->MakeEffectContext();
	EffectContext.AddSourceObject(SourceASC->GetAvatarActor());

	return SourceASC->MakeOutgoingSpec(DamageEffect->GetClass(), 1.f, EffectContext);
}

FGameplayEffectSpecHandle UGASGameplayEffectTypes::CreateInstantHealEffect(
	UAbilitySystemComponent* SourceASC,
	float HealAmount)
{
	if (!SourceASC)
	{
		return FGameplayEffectSpecHandle();
	}

	// Instant 타입의 GameplayEffect 생성
	UGameplayEffect* HealEffect = CreateGameplayEffect(EGameplayEffectDurationType::Instant);

	// Health 속성에 값을 설정 (양수 = 회복)
	const int32 Idx = HealEffect->Modifiers.Num();
	HealEffect->Modifiers.SetNum(Idx + 1);

	FGameplayModifierInfo& HealModifier = HealEffect->Modifiers[Idx];
	HealModifier.ModifierMagnitude = FScalableFloat(HealAmount);
	HealModifier.ModifierOp = EGameplayModOp::Additive;
	HealModifier.Attribute = UCharacterAttributeSet::GetHealthAttribute();

	// GameplayEffectSpec 생성 및 반환
	FGameplayEffectContextHandle EffectContext = SourceASC->MakeEffectContext();
	EffectContext.AddSourceObject(SourceASC->GetAvatarActor());

	return SourceASC->MakeOutgoingSpec(HealEffect->GetClass(), 1.f, EffectContext);
}

FGameplayEffectSpecHandle UGASGameplayEffectTypes::CreateHealthRegenerationEffect(
	UAbilitySystemComponent* SourceASC,
	float RegenPerSecond,
	float Duration)
{
	if (!SourceASC)
	{
		return FGameplayEffectSpecHandle();
	}

	// Duration 또는 Infinite 타입의 GameplayEffect 생성
	EGameplayEffectDurationType DurationType = (Duration > 0.f) ?
		EGameplayEffectDurationType::HasDuration :
		EGameplayEffectDurationType::Infinite;

	UGameplayEffect* RegenEffect = CreateGameplayEffect(DurationType, Duration);

	// Health 속성에 주기적으로 값을 추가
	const int32 Idx = RegenEffect->Modifiers.Num();
	RegenEffect->Modifiers.SetNum(Idx + 1);

	FGameplayModifierInfo& RegenModifier = RegenEffect->Modifiers[Idx];
	RegenModifier.ModifierMagnitude = FScalableFloat(RegenPerSecond);
	RegenModifier.ModifierOp = EGameplayModOp::Additive;
	RegenModifier.Attribute = UCharacterAttributeSet::GetHealthAttribute();

	// 주기 설정 (1초마다 실행)
	RegenEffect->Period = 1.0f;

	// GameplayEffectSpec 생성 및 반환
	FGameplayEffectContextHandle EffectContext = SourceASC->MakeEffectContext();
	EffectContext.AddSourceObject(SourceASC->GetAvatarActor());

	return SourceASC->MakeOutgoingSpec(RegenEffect->GetClass(), 1.f, EffectContext);
}

FGameplayEffectSpecHandle UGASGameplayEffectTypes::CreateStaminaCostEffect(
	UAbilitySystemComponent* SourceASC,
	float CostPerSecond,
	float Duration)
{
	if (!SourceASC)
	{
		return FGameplayEffectSpecHandle();
	}

	// Duration 또는 Infinite 타입의 GameplayEffect 생성
	EGameplayEffectDurationType DurationType = (Duration > 0.f) ?
		EGameplayEffectDurationType::HasDuration :
		EGameplayEffectDurationType::Infinite;

	UGameplayEffect* CostEffect = CreateGameplayEffect(DurationType, Duration);

	// Stamina 속성에 주기적으로 값을 감소 (음수)
	const int32 Idx = CostEffect->Modifiers.Num();
	CostEffect->Modifiers.SetNum(Idx + 1);

	FGameplayModifierInfo& CostModifier = CostEffect->Modifiers[Idx];
	CostModifier.ModifierMagnitude = FScalableFloat(-CostPerSecond); // 음수로 설정
	CostModifier.ModifierOp = EGameplayModOp::Additive;
	CostModifier.Attribute = UCharacterAttributeSet::GetStaminaAttribute();

	// 주기 설정 (1초마다 실행)
	CostEffect->Period = 1.0f;

	// GameplayEffectSpec 생성 및 반환
	FGameplayEffectContextHandle EffectContext = SourceASC->MakeEffectContext();
	EffectContext.AddSourceObject(SourceASC->GetAvatarActor());

	return SourceASC->MakeOutgoingSpec(CostEffect->GetClass(), 1.f, EffectContext);
}

FGameplayEffectSpecHandle UGASGameplayEffectTypes::CreateStaminaRegenerationEffect(
	UAbilitySystemComponent* SourceASC,
	float RegenPerSecond)
{
	if (!SourceASC)
	{
		return FGameplayEffectSpecHandle();
	}

	// Infinite 타입의 GameplayEffect 생성
	UGameplayEffect* RegenEffect = CreateGameplayEffect(EGameplayEffectDurationType::Infinite);

	// Stamina 속성에 주기적으로 값을 추가
	const int32 Idx = RegenEffect->Modifiers.Num();
	RegenEffect->Modifiers.SetNum(Idx + 1);

	FGameplayModifierInfo& RegenModifier = RegenEffect->Modifiers[Idx];
	RegenModifier.ModifierMagnitude = FScalableFloat(RegenPerSecond);
	RegenModifier.ModifierOp = EGameplayModOp::Additive;
	RegenModifier.Attribute = UCharacterAttributeSet::GetStaminaAttribute();

	// 주기 설정 (1초마다 실행)
	RegenEffect->Period = 1.0f;

	// GameplayEffectSpec 생성 및 반환
	FGameplayEffectContextHandle EffectContext = SourceASC->MakeEffectContext();
	EffectContext.AddSourceObject(SourceASC->GetAvatarActor());

	return SourceASC->MakeOutgoingSpec(RegenEffect->GetClass(), 1.f, EffectContext);
}

FGameplayEffectSpecHandle UGASGameplayEffectTypes::CreateMoveSpeedModifierEffect(
	UAbilitySystemComponent* SourceASC,
	float SpeedMultiplier,
	float Duration)
{
	if (!SourceASC)
	{
		return FGameplayEffectSpecHandle();
	}

	// Duration 또는 Infinite 타입의 GameplayEffect 생성
	EGameplayEffectDurationType DurationType = (Duration > 0.f) ?
		EGameplayEffectDurationType::HasDuration :
		EGameplayEffectDurationType::Infinite;

	UGameplayEffect* SpeedEffect = CreateGameplayEffect(DurationType, Duration);

	// MoveSpeed 속성에 배율 적용
	const int32 Idx = SpeedEffect->Modifiers.Num();
	SpeedEffect->Modifiers.SetNum(Idx + 1);

	FGameplayModifierInfo& SpeedModifier = SpeedEffect->Modifiers[Idx];

	// 간단한 방식: 고정된 속도 증가량 사용
	// 기본 이동속도 600 기준, SpeedMultiplier 1.5 -> 증가량 300
	// 실제 프로젝트에서는 AttributeBased Modifier를 사용하는 것이 좋음
	const float BaseSpeed = 600.f; // CharacterMovement 기본 속도
	const float SpeedIncrease = BaseSpeed * (SpeedMultiplier - 1.f);

	SpeedModifier.ModifierMagnitude = FScalableFloat(SpeedIncrease);
	SpeedModifier.ModifierOp = EGameplayModOp::Additive; // 증가량을 더함
	SpeedModifier.Attribute = UCharacterAttributeSet::GetMoveSpeedAttribute();

	// GameplayEffectSpec 생성 및 반환
	FGameplayEffectContextHandle EffectContext = SourceASC->MakeEffectContext();
	EffectContext.AddSourceObject(SourceASC->GetAvatarActor());

	return SourceASC->MakeOutgoingSpec(SpeedEffect->GetClass(), 1.f, EffectContext);
}

FGameplayEffectSpecHandle UGASGameplayEffectTypes::CreateAmmoConsumptionEffect(
	UAbilitySystemComponent* SourceASC,
	float AmmoToConsume)
{
	if (!SourceASC)
	{
		return FGameplayEffectSpecHandle();
	}

	// Instant 타입의 GameplayEffect 생성
	UGameplayEffect* AmmoEffect = CreateGameplayEffect(EGameplayEffectDurationType::Instant);

	// CurrentAmmo 속성에 값을 감소 (음수)
	const int32 Idx = AmmoEffect->Modifiers.Num();
	AmmoEffect->Modifiers.SetNum(Idx + 1);

	FGameplayModifierInfo& AmmoModifier = AmmoEffect->Modifiers[Idx];
	AmmoModifier.ModifierMagnitude = FScalableFloat(-AmmoToConsume); // 음수로 설정
	AmmoModifier.ModifierOp = EGameplayModOp::Additive;
	AmmoModifier.Attribute = UAmmoAttributeSet::GetCurrentAmmoAttribute();

	// GameplayEffectSpec 생성 및 반환
	FGameplayEffectContextHandle EffectContext = SourceASC->MakeEffectContext();
	EffectContext.AddSourceObject(SourceASC->GetAvatarActor());

	return SourceASC->MakeOutgoingSpec(AmmoEffect->GetClass(), 1.f, EffectContext);
}

FGameplayEffectSpecHandle UGASGameplayEffectTypes::CreateReloadEffect(
	UAbilitySystemComponent* SourceASC,
	float AmmoToReload)
{
	if (!SourceASC)
	{
		return FGameplayEffectSpecHandle();
	}

	// Instant 타입의 GameplayEffect 생성
	UGameplayEffect* ReloadEffect = CreateGameplayEffect(EGameplayEffectDurationType::Instant);

	// CurrentAmmo 증가
	int32 Idx = ReloadEffect->Modifiers.Num();
	ReloadEffect->Modifiers.SetNum(Idx + 1);

	FGameplayModifierInfo& CurrentAmmoModifier = ReloadEffect->Modifiers[Idx];
	CurrentAmmoModifier.ModifierMagnitude = FScalableFloat(AmmoToReload);
	CurrentAmmoModifier.ModifierOp = EGameplayModOp::Additive;
	CurrentAmmoModifier.Attribute = UAmmoAttributeSet::GetCurrentAmmoAttribute();

	// ReserveAmmo 감소
	Idx = ReloadEffect->Modifiers.Num();
	ReloadEffect->Modifiers.SetNum(Idx + 1);

	FGameplayModifierInfo& ReserveAmmoModifier = ReloadEffect->Modifiers[Idx];
	ReserveAmmoModifier.ModifierMagnitude = FScalableFloat(-AmmoToReload); // 음수로 설정
	ReserveAmmoModifier.ModifierOp = EGameplayModOp::Additive;
	ReserveAmmoModifier.Attribute = UAmmoAttributeSet::GetReserveAmmoAttribute();

	// GameplayEffectSpec 생성 및 반환
	FGameplayEffectContextHandle EffectContext = SourceASC->MakeEffectContext();
	EffectContext.AddSourceObject(SourceASC->GetAvatarActor());

	return SourceASC->MakeOutgoingSpec(ReloadEffect->GetClass(), 1.f, EffectContext);
}

UGameplayEffect* UGASGameplayEffectTypes::CreateGameplayEffect(
	EGameplayEffectDurationType DurationType,
	float Duration)
{
	// 새로운 GameplayEffect 생성
	UGameplayEffect* NewEffect = NewObject<UGameplayEffect>(GetTransientPackage(), FName(TEXT("GameplayEffect")));

	// Duration 타입 설정
	NewEffect->DurationPolicy = DurationType;

	// Duration 값 설정 (HasDuration인 경우만)
	if (DurationType == EGameplayEffectDurationType::HasDuration)
	{
		NewEffect->DurationMagnitude = FGameplayEffectModifierMagnitude(FScalableFloat(Duration));
	}

	return NewEffect;
}
