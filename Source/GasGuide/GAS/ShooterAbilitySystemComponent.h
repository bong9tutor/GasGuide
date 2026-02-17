// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "ShooterAbilitySystemComponent.generated.h"

class UShooterGameplayAbility;

/**
 * UShooterAbilitySystemComponent
 * Shooter 게임에 특화된 AbilitySystemComponent
 *
 * 기능:
 * - 어빌리티 부여 및 제거
 * - 입력 바인딩
 * - 속성 변경 델리게이트
 * - GameplayEffect 적용 헬퍼 함수
 */
UCLASS()
class GASGUIDE_API UShooterAbilitySystemComponent : public UAbilitySystemComponent
{
	GENERATED_BODY()

public:
	UShooterAbilitySystemComponent();

	// ===================================================================
	// 어빌리티 관리
	// ===================================================================

	/**
	 * GiveAbility
	 * 어빌리티를 부여하고 입력에 바인딩
	 *
	 * @param AbilityClass - 부여할 어빌리티 클래스
	 * @param Level - 어빌리티 레벨
	 * @param InputID - 입력 ID
	 * @return 부여된 어빌리티의 핸들
	 */
	UFUNCTION(BlueprintCallable, Category = "Abilities")
	FGameplayAbilitySpecHandle GiveAbility(TSubclassOf<UShooterGameplayAbility> AbilityClass, int32 Level = 1, int32 InputID = -1);

	/**
	 * GiveAbilities
	 * 여러 어빌리티를 한 번에 부여
	 *
	 * @param AbilityClasses - 부여할 어빌리티 클래스 배열
	 * @param Level - 어빌리티 레벨
	 */
	UFUNCTION(BlueprintCallable, Category = "Abilities")
	void GiveAbilities(const TArray<TSubclassOf<UShooterGameplayAbility>>& AbilityClasses, int32 Level = 1);

	/**
	 * RemoveAbility
	 * 어빌리티 제거
	 *
	 * @param Handle - 제거할 어빌리티의 핸들
	 */
	UFUNCTION(BlueprintCallable, Category = "Abilities")
	void RemoveAbility(FGameplayAbilitySpecHandle Handle);

	/**
	 * RemoveAllAbilities
	 * 모든 어빌리티 제거
	 */
	UFUNCTION(BlueprintCallable, Category = "Abilities")
	void RemoveAllAbilities();

	/**
	 * TryActivateAbilityByClass
	 * 클래스로 어빌리티 활성화 시도
	 *
	 * @param AbilityClass - 활성화할 어빌리티 클래스
	 * @return 활성화 성공 여부
	 * (부모 클래스에서 이미 UFUNCTION으로 선언됨)
	 */
	bool TryActivateAbilityByClass(TSubclassOf<UShooterGameplayAbility> AbilityClass);

	// ===================================================================
	// GameplayEffect 관리
	// ===================================================================

	/**
	 * ApplyGameplayEffectToSelf
	 * 자신에게 GameplayEffect 적용
	 *
	 * @param EffectClass - 적용할 GameplayEffect 클래스
	 * @param Level - 이펙트 레벨
	 * @return 적용된 이펙트의 핸들
	 */
	UFUNCTION(BlueprintCallable, Category = "GameplayEffects")
	FActiveGameplayEffectHandle ApplyGameplayEffectToSelf(
		TSubclassOf<UGameplayEffect> EffectClass,
		float Level = 1.f);

	/**
	 * ApplyGameplayEffectToTarget
	 * 타겟에게 GameplayEffect 적용
	 *
	 * @param EffectClass - 적용할 GameplayEffect 클래스
	 * @param Target - 타겟 AbilitySystemComponent
	 * @param Level - 이펙트 레벨
	 * @return 적용된 이펙트의 핸들
	 */
	UFUNCTION(BlueprintCallable, Category = "GameplayEffects")
	FActiveGameplayEffectHandle ApplyGameplayEffectToTarget(
		TSubclassOf<UGameplayEffect> EffectClass,
		UAbilitySystemComponent* Target,
		float Level = 1.f);

	/**
	 * RemoveGameplayEffect
	 * GameplayEffect 제거
	 *
	 * @param Handle - 제거할 이펙트의 핸들
	 */
	UFUNCTION(BlueprintCallable, Category = "GameplayEffects")
	void RemoveGameplayEffect(FActiveGameplayEffectHandle Handle);

	// ===================================================================
	// 속성 조회
	// ===================================================================

	/**
	 * GetAttributeValue
	 * 속성 값 가져오기
	 *
	 * @param Attribute - 조회할 속성
	 * @param bFound - 속성을 찾았는지 여부 (출력)
	 * @return 속성 값
	 */
	UFUNCTION(BlueprintPure, Category = "Attributes")
	float GetAttributeValue(FGameplayAttribute Attribute, bool& bFound) const;

	/**
	 * SetAttributeValue
	 * 속성 값 설정 (즉시)
	 * 주의: 일반적으로 GameplayEffect를 사용하는 것이 권장됨
	 *
	 * @param Attribute - 설정할 속성
	 * @param NewValue - 새로운 값
	 */
	UFUNCTION(BlueprintCallable, Category = "Attributes")
	void SetAttributeValue(FGameplayAttribute Attribute, float NewValue);

	// ===================================================================
	// 델리게이트
	// ===================================================================

	/**
	 * OnAttributeChanged
	 * 속성이 변경되었을 때 호출되는 델리게이트
	 */
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnAttributeChanged, FGameplayAttribute, Attribute, float, NewValue, float, OldValue);

	/**
	 * HealthChangedDelegate
	 * Health 속성 변경 델리게이트
	 */
	UPROPERTY(BlueprintAssignable, Category = "Attributes")
	FOnAttributeChanged HealthChangedDelegate;

	/**
	 * StaminaChangedDelegate
	 * Stamina 속성 변경 델리게이트
	 */
	UPROPERTY(BlueprintAssignable, Category = "Attributes")
	FOnAttributeChanged StaminaChangedDelegate;

	/**
	 * AmmoChangedDelegate
	 * CurrentAmmo 속성 변경 델리게이트
	 */
	UPROPERTY(BlueprintAssignable, Category = "Attributes")
	FOnAttributeChanged AmmoChangedDelegate;

	/**
	 * InitializeAttributeChangeCallbacks
	 * 속성 변경 콜백 초기화
	 */
	UFUNCTION(BlueprintCallable, Category = "Attributes")
	void InitializeAttributeChangeCallbacks();

protected:
	/**
	 * OnAttributeChangedInternal
	 * 속성 변경 내부 콜백
	 */
	void OnAttributeChangedInternal(const FOnAttributeChangeData& Data);

	/** 속성 변경 콜백이 초기화되었는지 여부 */
	bool bAttributeCallbacksInitialized = false;
};
