// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "ShooterGameplayAbility.h"
#include "GA_Reload.generated.h"

/**
 * UGA_Reload
 * 재장전 어빌리티
 *
 * 기능:
 * - ReserveAmmo에서 CurrentAmmo로 탄약 이동
 * - 재장전 애니메이션 재생 (몽타주)
 * - 재장전 중에는 다른 행동 불가
 *
 * 사용 방법:
 * 1. R 키 누름 -> ActivateAbility 호출
 * 2. 재장전 애니메이션 재생
 * 3. 애니메이션 완료 시 탄약 이동
 * 4. 어빌리티 종료
 */
UCLASS()
class GASGUIDE_API UGA_Reload : public UShooterGameplayAbility
{
	GENERATED_BODY()

public:
	UGA_Reload();

	// ===================================================================
	// GameplayAbility 인터페이스
	// ===================================================================

	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData* TriggerEventData) override;

	virtual bool CanActivateAbility(const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayTagContainer* SourceTags = nullptr,
		const FGameplayTagContainer* TargetTags = nullptr,
		OUT FGameplayTagContainer* OptionalRelevantTags = nullptr) const override;

	// ===================================================================
	// 어빌리티 설정
	// ===================================================================

	/**
	 * ReloadDuration
	 * 재장전 시간 (초)
	 */
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly, Category = "Reload")
	float ReloadDuration = 2.0f;

	/**
	 * ReloadMontage
	 * 재장전 애니메이션 몽타주
	 */
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly, Category = "Reload")
	TObjectPtr<UAnimMontage> ReloadMontage;

protected:
	/**
	 * CompleteReload
	 * 재장전 완료 (탄약 이동)
	 */
	UFUNCTION()
	void CompleteReload();

	/**
	 * OnMontageCompleted
	 * 애니메이션 몽타주 완료 콜백
	 */
	UFUNCTION()
	void OnMontageCompleted(UAnimMontage* Montage, bool bInterrupted);

	/**
	 * OnMontageCancelled
	 * 애니메이션 몽타주 취소 콜백
	 */
	UFUNCTION()
	void OnMontageCancelled(UAnimMontage* Montage, bool bInterrupted);

private:
	FTimerHandle ReloadTimerHandle;
};
