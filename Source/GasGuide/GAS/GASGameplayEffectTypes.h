// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameplayEffect.h"
#include "GASGameplayEffectTypes.generated.h"

/**
 * GASGameplayEffectTypes
 * GameplayEffect를 C++에서 생성하고 설정하는 유틸리티 클래스
 *
 * GameplayEffect는 일반적으로 블루프린트에서 생성하지만,
 * C++에서 동적으로 생성해야 할 때 유용한 헬퍼 함수들을 제공합니다.
 *
 * GameplayEffect의 세 가지 Duration 타입:
 * 1. Instant: 즉시 실행되고 끝남 (예: 즉시 데미지, 즉시 힐)
 * 2. Duration: 일정 시간 동안 지속 (예: 5초간 지속되는 버프)
 * 3. Infinite: 무한히 지속되며, 수동으로 제거해야 함 (예: 패시브 효과)
 */
UCLASS()
class GASGUIDE_API UGASGameplayEffectTypes : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	// ===================================================================
	// GameplayEffect 생성 헬퍼 함수들
	// ===================================================================

	/**
	 * CreateInstantDamageEffect
	 * 즉시 데미지를 입히는 GameplayEffect 생성
	 *
	 * @param DamageAmount - 가할 데미지 양
	 * @return 생성된 GameplayEffectSpec (ASC에 적용 가능)
	 */
	UFUNCTION(BlueprintCallable, Category = "GAS|GameplayEffect")
	static FGameplayEffectSpecHandle CreateInstantDamageEffect(
		UAbilitySystemComponent* SourceASC,
		float DamageAmount);

	/**
	 * CreateInstantHealEffect
	 * 즉시 체력을 회복하는 GameplayEffect 생성
	 *
	 * @param HealAmount - 회복할 체력 양
	 * @return 생성된 GameplayEffectSpec
	 */
	UFUNCTION(BlueprintCallable, Category = "GAS|GameplayEffect")
	static FGameplayEffectSpecHandle CreateInstantHealEffect(
		UAbilitySystemComponent* SourceASC,
		float HealAmount);

	/**
	 * CreateHealthRegenerationEffect
	 * 지속적으로 체력을 회복하는 GameplayEffect 생성
	 *
	 * @param RegenPerSecond - 초당 회복량
	 * @param Duration - 지속 시간 (0 = 무한)
	 * @return 생성된 GameplayEffectSpec
	 */
	UFUNCTION(BlueprintCallable, Category = "GAS|GameplayEffect")
	static FGameplayEffectSpecHandle CreateHealthRegenerationEffect(
		UAbilitySystemComponent* SourceASC,
		float RegenPerSecond,
		float Duration = 0.f);

	/**
	 * CreateStaminaCostEffect
	 * 스태미나를 소모하는 GameplayEffect 생성
	 *
	 * @param CostPerSecond - 초당 스태미나 소모량
	 * @param Duration - 지속 시간 (0 = 무한)
	 * @return 생성된 GameplayEffectSpec
	 */
	UFUNCTION(BlueprintCallable, Category = "GAS|GameplayEffect")
	static FGameplayEffectSpecHandle CreateStaminaCostEffect(
		UAbilitySystemComponent* SourceASC,
		float CostPerSecond,
		float Duration = 0.f);

	/**
	 * CreateStaminaRegenerationEffect
	 * 스태미나를 재생하는 GameplayEffect 생성
	 *
	 * @param RegenPerSecond - 초당 재생량
	 * @return 생성된 GameplayEffectSpec (무한 지속)
	 */
	UFUNCTION(BlueprintCallable, Category = "GAS|GameplayEffect")
	static FGameplayEffectSpecHandle CreateStaminaRegenerationEffect(
		UAbilitySystemComponent* SourceASC,
		float RegenPerSecond);

	/**
	 * CreateMoveSpeedModifierEffect
	 * 이동 속도를 변경하는 GameplayEffect 생성
	 *
	 * @param SpeedMultiplier - 속도 배율 (1.5 = 150% 속도, 0.5 = 50% 속도)
	 * @param Duration - 지속 시간 (0 = 무한)
	 * @return 생성된 GameplayEffectSpec
	 */
	UFUNCTION(BlueprintCallable, Category = "GAS|GameplayEffect")
	static FGameplayEffectSpecHandle CreateMoveSpeedModifierEffect(
		UAbilitySystemComponent* SourceASC,
		float SpeedMultiplier,
		float Duration = 0.f);

	/**
	 * CreateAmmoConsumptionEffect
	 * 탄약을 소모하는 GameplayEffect 생성
	 *
	 * @param AmmoToConsume - 소모할 탄약 수
	 * @return 생성된 GameplayEffectSpec
	 */
	UFUNCTION(BlueprintCallable, Category = "GAS|GameplayEffect")
	static FGameplayEffectSpecHandle CreateAmmoConsumptionEffect(
		UAbilitySystemComponent* SourceASC,
		float AmmoToConsume);

	/**
	 * CreateReloadEffect
	 * 재장전을 수행하는 GameplayEffect 생성
	 * ReserveAmmo에서 CurrentAmmo로 탄약을 이동
	 *
	 * @param AmmoToReload - 재장전할 탄약 수
	 * @return 생성된 GameplayEffectSpec
	 */
	UFUNCTION(BlueprintCallable, Category = "GAS|GameplayEffect")
	static FGameplayEffectSpecHandle CreateReloadEffect(
		UAbilitySystemComponent* SourceASC,
		float AmmoToReload);

private:
	/**
	 * CreateGameplayEffect
	 * 범용 GameplayEffect 생성 헬퍼 함수
	 * 내부적으로 사용됨
	 */
	static UGameplayEffect* CreateGameplayEffect(
		EGameplayEffectDurationType DurationType,
		float Duration = 0.f);
};
