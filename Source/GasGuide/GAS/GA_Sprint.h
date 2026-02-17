// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "ShooterGameplayAbility.h"
#include "GA_Sprint.generated.h"

/**
 * UGA_Sprint
 * 달리기 어빌리티
 *
 * 기능:
 * - 스태미나를 소모하며 이동 속도 증가
 * - 스태미나가 0이 되면 자동으로 취소
 * - 입력을 떼면 종료
 *
 * 사용 방법:
 * 1. Shift 키 누름 -> ActivateAbility 호출
 * 2. 스태미나 소모 GameplayEffect 적용
 * 3. 이동 속도 증가 GameplayEffect 적용
 * 4. Shift 키를 떼거나 스태미나 소진 -> EndAbility 호출
 */
UCLASS()
class GASGUIDE_API UGA_Sprint : public UShooterGameplayAbility
{
	GENERATED_BODY()

public:
	UGA_Sprint();

	// ===================================================================
	// GameplayAbility 인터페이스
	// ===================================================================

	/**
	 * ActivateAbility
	 * 달리기 시작
	 */
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData* TriggerEventData) override;

	/**
	 * EndAbility
	 * 달리기 종료
	 */
	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		bool bReplicateEndAbility,
		bool bWasCancelled) override;

	/**
	 * CanActivateAbility
	 * 스태미나가 충분한지 체크
	 */
	virtual bool CanActivateAbility(const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayTagContainer* SourceTags = nullptr,
		const FGameplayTagContainer* TargetTags = nullptr,
		OUT FGameplayTagContainer* OptionalRelevantTags = nullptr) const override;

	// ===================================================================
	// 어빌리티 설정
	// ===================================================================

	/**
	 * SprintSpeedMultiplier
	 * 달리기 시 이동 속도 배율
	 * 예: 1.5 = 150% 속도
	 */
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly, Category = "Sprint")
	float SprintSpeedMultiplier = 1.5f;

	/**
	 * StaminaCostPerSecond
	 * 초당 스태미나 소모량
	 */
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly, Category = "Sprint")
	float StaminaCostPerSecond = 10.f;

	/**
	 * MinStaminaToSprint
	 * 달리기를 시작하기 위한 최소 스태미나
	 */
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly, Category = "Sprint")
	float MinStaminaToSprint = 10.f;

protected:
	/**
	 * StaminaCostEffectHandle
	 * 스태미나 소모 GameplayEffect의 핸들
	 * EndAbility에서 제거하기 위해 저장
	 */
	FActiveGameplayEffectHandle StaminaCostEffectHandle;

	/**
	 * SpeedBuffEffectHandle
	 * 이동 속도 증가 GameplayEffect의 핸들
	 * EndAbility에서 제거하기 위해 저장
	 */
	FActiveGameplayEffectHandle SpeedBuffEffectHandle;

	/**
	 * OnStaminaDepleted
	 * 스태미나가 소진되었을 때 호출되는 콜백
	 * Note: UFUNCTION이 아닌 일반 델리게이트 콜백으로 사용
	 */
	void OnStaminaDepleted(const FOnAttributeChangeData& Data);
};
