// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "ShooterGameplayAbility.h"
#include "GA_Jump.generated.h"

/**
 * UGA_Jump
 * 점프 어빌리티
 *
 * 기능:
 * - 스태미나를 소모하며 점프 실행
 * - 공중에 있을 때는 점프 불가
 * - 스태미나가 부족하면 점프 불가
 *
 * 사용 방법:
 * 1. Space 키 누름 -> ActivateAbility 호출
 * 2. 스태미나 소모 (즉시)
 * 3. Character->Jump() 호출
 * 4. 어빌리티 자동 종료
 */
UCLASS()
class GASGUIDE_API UGA_Jump : public UShooterGameplayAbility
{
	GENERATED_BODY()

public:
	UGA_Jump();

	// ===================================================================
	// GameplayAbility 인터페이스
	// ===================================================================

	/**
	 * ActivateAbility
	 * 점프 실행
	 */
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData* TriggerEventData) override;

	/**
	 * CanActivateAbility
	 * 점프 가능 여부 체크
	 * - 스태미나 충분 여부
	 * - 땅에 있는지 여부
	 */
	virtual bool CanActivateAbility(const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayTagContainer* SourceTags = nullptr,
		const FGameplayTagContainer* TargetTags = nullptr,
		OUT FGameplayTagContainer* OptionalRelevantTags = nullptr) const override;

	/**
	 * InputReleased
	 * 점프 키를 떼면 호출 (점프 높이 조절용)
	 */
	virtual void InputReleased(const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo) override;

	/**
	 * CancelAbility
	 * 점프 취소
	 */
	virtual void CancelAbility(const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		bool bReplicateCancelAbility) override;

	// ===================================================================
	// 어빌리티 설정
	// ===================================================================

	/**
	 * StaminaCost
	 * 점프 1회당 스태미나 소모량
	 */
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly, Category = "Jump")
	float StaminaCost = 20.f;

	/**
	 * MinStaminaToJump
	 * 점프를 하기 위한 최소 스태미나
	 */
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly, Category = "Jump")
	float MinStaminaToJump = 20.f;

protected:
	/**
	 * OnLanded
	 * 착지 시 호출되는 콜백
	 */
	UFUNCTION()
	void OnLanded(const FHitResult& Hit);
};
