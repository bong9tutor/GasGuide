// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "ShooterGameplayAbility.h"
#include "GA_Shoot.generated.h"

/**
 * UGA_Shoot
 * 사격 어빌리티
 *
 * 기능:
 * - 탄약을 소모하며 라인 트레이스 수행
 * - 적에게 맞으면 데미지 GameplayEffect 적용
 * - 크리티컬 확률에 따라 데미지 증가
 * - 탄약이 0이면 사격 불가
 *
 * 사용 방법:
 * 1. 마우스 좌클릭 -> ActivateAbility 호출
 * 2. 탄약 소모
 * 3. 라인 트레이스로 타겟 감지
 * 4. 타겟에게 데미지 적용
 * 5. 어빌리티 자동 종료
 */
UCLASS()
class GASGUIDE_API UGA_Shoot : public UShooterGameplayAbility
{
	GENERATED_BODY()

public:
	UGA_Shoot();

	// ===================================================================
	// GameplayAbility 인터페이스
	// ===================================================================

	/**
	 * ActivateAbility
	 * 사격 실행
	 */
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData* TriggerEventData) override;

	/**
	 * CanActivateAbility
	 * 사격 가능 여부 체크
	 * - 탄약이 충분한지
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
	 * WeaponRange
	 * 무기 사거리 (라인 트레이스 길이)
	 */
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly, Category = "Shooting")
	float WeaponRange = 10000.f;

	/**
	 * BaseDamage
	 * 기본 데미지 (AttackPower와 곱해짐)
	 */
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly, Category = "Shooting")
	float BaseDamage = 10.f;

	/**
	 * bUseSpread
	 * 탄 퍼짐 사용 여부
	 */
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly, Category = "Shooting")
	bool bUseSpread = true;

	/**
	 * SpreadAngle
	 * 탄 퍼짐 각도 (도 단위)
	 */
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly, Category = "Shooting", meta = (EditCondition = "bUseSpread"))
	float SpreadAngle = 2.f;

	/**
	 * AmmoConsumption
	 * 사격 1회당 탄약 소모량
	 */
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly, Category = "Shooting")
	float AmmoConsumption = 1.f;

protected:
	/**
	 * PerformLineTrace
	 * 라인 트레이스를 수행하여 타겟 감지
	 *
	 * @param OutHitResult - 히트 결과
	 * @return 히트 성공 여부
	 */
	bool PerformLineTrace(FHitResult& OutHitResult);

	/**
	 * ApplyDamageToTarget
	 * 타겟에게 데미지 GameplayEffect 적용
	 *
	 * @param Target - 데미지를 받을 타겟
	 * @param Damage - 적용할 데미지 양
	 */
	void ApplyDamageToTarget(AActor* Target, float Damage);

	/**
	 * CalculateDamage
	 * 크리티컬을 고려한 최종 데미지 계산
	 *
	 * @param bOutIsCritical - 크리티컬 발동 여부 (출력)
	 * @return 최종 데미지 양
	 */
	float CalculateDamage(bool& bOutIsCritical);

	/**
	 * GetMuzzleLocation
	 * 총구 위치 가져오기 (라인 트레이스 시작점)
	 */
	FVector GetMuzzleLocation() const;

	/**
	 * GetMuzzleDirection
	 * 총구 방향 가져오기 (탄 퍼짐 적용)
	 */
	FVector GetMuzzleDirection() const;
};
