// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "AbilitySystemComponent.h"
#include "CombatAttributeSet.generated.h"

#define ATTRIBUTE_ACCESSORS(ClassName, PropertyName) \
	GAMEPLAYATTRIBUTE_PROPERTY_GETTER(ClassName, PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_GETTER(PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_SETTER(PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_INITTER(PropertyName)

/**
 * CombatAttributeSet
 * 전투 관련 속성(공격력, 방어력, 크리티컬)을 관리하는 AttributeSet
 *
 * 이 AttributeSet은 데미지 계산에 사용되는 속성들을 포함합니다:
 * - AttackPower: 기본 공격력
 * - Defense: 방어력 (받는 데미지 감소)
 * - CriticalChance: 크리티컬 확률 (0-100%)
 * - CriticalDamage: 크리티컬 발동 시 데미지 배율 (예: 1.5 = 150%)
 */
UCLASS()
class GASGUIDE_API UCombatAttributeSet : public UAttributeSet
{
	GENERATED_BODY()

public:
	UCombatAttributeSet();

	// AttributeSet 인터페이스
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue) override;
	virtual void PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data) override;

	// ===================================================================
	// 공격(Attack) 관련 속성
	// ===================================================================

	/**
	 * AttackPower (공격력)
	 * - 기본 공격 데미지를 결정
	 * - 무기나 버프로 증가 가능
	 * - 데미지 계산 시 기본값으로 사용
	 */
	UPROPERTY(BlueprintReadOnly, Category = "Attributes|Combat", ReplicatedUsing = OnRep_AttackPower)
	FGameplayAttributeData AttackPower;
	ATTRIBUTE_ACCESSORS(UCombatAttributeSet, AttackPower)

	// ===================================================================
	// 방어(Defense) 관련 속성
	// ===================================================================

	/**
	 * Defense (방어력)
	 * - 받는 데미지를 감소시킴
	 * - 데미지 계산 공식: FinalDamage = RawDamage * (100 / (100 + Defense))
	 * - 예: Defense 25 -> 데미지 20% 감소
	 */
	UPROPERTY(BlueprintReadOnly, Category = "Attributes|Combat", ReplicatedUsing = OnRep_Defense)
	FGameplayAttributeData Defense;
	ATTRIBUTE_ACCESSORS(UCombatAttributeSet, Defense)

	// ===================================================================
	// 크리티컬(Critical) 관련 속성
	// ===================================================================

	/**
	 * CriticalChance (크리티컬 확률)
	 * - 크리티컬이 발동할 확률 (0-100)
	 * - 크리티컬 발동 시 CriticalDamage 배율 적용
	 * - 예: 25.0 = 25% 확률로 크리티컬 발동
	 */
	UPROPERTY(BlueprintReadOnly, Category = "Attributes|Combat", ReplicatedUsing = OnRep_CriticalChance)
	FGameplayAttributeData CriticalChance;
	ATTRIBUTE_ACCESSORS(UCombatAttributeSet, CriticalChance)

	/**
	 * CriticalDamage (크리티컬 데미지 배율)
	 * - 크리티컬 발동 시 적용되는 데미지 배율
	 * - 예: 1.5 = 크리티컬 시 150% 데미지
	 *      2.0 = 크리티컬 시 200% 데미지
	 */
	UPROPERTY(BlueprintReadOnly, Category = "Attributes|Combat", ReplicatedUsing = OnRep_CriticalDamage)
	FGameplayAttributeData CriticalDamage;
	ATTRIBUTE_ACCESSORS(UCombatAttributeSet, CriticalDamage)

	// ===================================================================
	// 메타 속성 (Meta Attributes)
	// ===================================================================
	// 메타 속성은 직접 저장되지 않고, 다른 속성을 수정하는 데 사용됩니다.
	// 예: Damage 메타 속성 -> Health 속성 감소

	/**
	 * Damage (데미지 메타 속성)
	 * - GameplayEffect를 통해 전달되는 데미지 값
	 * - 이 값은 저장되지 않고, PostGameplayEffectExecute에서 Health를 감소시키는 데 사용
	 * - Defense, CriticalChance 등이 적용된 최종 데미지 값
	 */
	UPROPERTY(BlueprintReadOnly, Category = "Attributes|Meta")
	FGameplayAttributeData Damage;
	ATTRIBUTE_ACCESSORS(UCombatAttributeSet, Damage)

protected:
	// ===================================================================
	// 리플리케이션 콜백 함수들
	// ===================================================================

	UFUNCTION()
	virtual void OnRep_AttackPower(const FGameplayAttributeData& OldAttackPower);

	UFUNCTION()
	virtual void OnRep_Defense(const FGameplayAttributeData& OldDefense);

	UFUNCTION()
	virtual void OnRep_CriticalChance(const FGameplayAttributeData& OldCriticalChance);

	UFUNCTION()
	virtual void OnRep_CriticalDamage(const FGameplayAttributeData& OldCriticalDamage);
};
