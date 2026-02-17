// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "ShooterGameplayAbility.h"
#include "GA_Aim.generated.h"

/**
 * UGA_Aim
 * 조준 어빌리티
 *
 * 기능:
 * - 카메라 줌인
 * - 이동 속도 감소
 * - 우클릭 유지 중 지속
 *
 * 사용 방법:
 * 1. 마우스 우클릭 유지 -> ActivateAbility 호출
 * 2. 카메라 FOV 감소 (줌인)
 * 3. 이동 속도 감소 GameplayEffect 적용
 * 4. 우클릭 해제 -> EndAbility 호출
 */
UCLASS()
class GASGUIDE_API UGA_Aim : public UShooterGameplayAbility
{
	GENERATED_BODY()

public:
	UGA_Aim();

	// ===================================================================
	// GameplayAbility 인터페이스
	// ===================================================================

	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData* TriggerEventData) override;

	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		bool bReplicateEndAbility,
		bool bWasCancelled) override;

	// ===================================================================
	// 어빌리티 설정
	// ===================================================================

	/**
	 * AimFOV
	 * 조준 시 카메라 FOV (Field of View)
	 * 낮을수록 줌인 효과
	 */
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly, Category = "Aim")
	float AimFOV = 65.f;

	/**
	 * NormalFOV
	 * 일반 상태의 카메라 FOV
	 */
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly, Category = "Aim")
	float NormalFOV = 90.f;

	/**
	 * FOVInterpSpeed
	 * FOV 변경 보간 속도
	 */
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly, Category = "Aim")
	float FOVInterpSpeed = 10.f;

	/**
	 * AimSpeedMultiplier
	 * 조준 시 이동 속도 배율
	 * 예: 0.5 = 50% 속도
	 */
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly, Category = "Aim")
	float AimSpeedMultiplier = 0.5f;

protected:
	/**
	 * SpeedDebuffEffectHandle
	 * 이동 속도 감소 GameplayEffect의 핸들
	 */
	FActiveGameplayEffectHandle SpeedDebuffEffectHandle;

	/**
	 * UpdateFOV
	 * FOV를 타겟 값으로 보간하는 Tick 함수
	 */
	UFUNCTION()
	void UpdateFOV(float DeltaTime);

	/** 타겟 FOV 값 */
	float TargetFOV;

	/** 현재 FOV 값 */
	float CurrentFOV;
};
