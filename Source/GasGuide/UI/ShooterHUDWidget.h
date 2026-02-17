// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "GameplayTagContainer.h"
#include "ShooterHUDWidget.generated.h"

class AShooterCharacterBase;
class UShooterAbilitySystemComponent;
class UProgressBar;
class UTextBlock;

/**
 * UShooterHUDWidget
 * Shooter 게임의 메인 HUD 위젯
 *
 * 표시 정보:
 * - Health Bar (체력바)
 * - Stamina Bar (스태미나바)
 * - Ammo Counter (탄약 카운터)
 * - Crosshair (조준점)
 *
 * GAS 속성 변경 시 자동으로 업데이트됨
 */
UCLASS()
class GASGUIDE_API UShooterHUDWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	// ===================================================================
	// UUserWidget 인터페이스
	// ===================================================================

	virtual void NativeConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	// ===================================================================
	// 초기화
	// ===================================================================

	/**
	 * InitializeWithCharacter
	 * 캐릭터와 연결하여 초기화
	 *
	 * @param Character - 연결할 캐릭터
	 */
	UFUNCTION(BlueprintCallable, Category = "HUD")
	void InitializeWithCharacter(AShooterCharacterBase* Character);

	// ===================================================================
	// UI 업데이트 함수 (블루프린트에서 구현)
	// ===================================================================

	/**
	 * UpdateHealthBar
	 * 체력바 업데이트
	 *
	 * @param HealthPercent - 체력 퍼센트 (0-1)
	 * @param CurrentHealth - 현재 체력
	 * @param MaxHealth - 최대 체력
	 */
	UFUNCTION(BlueprintImplementableEvent, Category = "HUD")
	void UpdateHealthBar(float HealthPercent, float CurrentHealth, float MaxHealth);

	/**
	 * UpdateStaminaBar
	 * 스태미나바 업데이트
	 *
	 * @param StaminaPercent - 스태미나 퍼센트 (0-1)
	 * @param CurrentStamina - 현재 스태미나
	 * @param MaxStamina - 최대 스태미나
	 */
	UFUNCTION(BlueprintImplementableEvent, Category = "HUD")
	void UpdateStaminaBar(float StaminaPercent, float CurrentStamina, float MaxStamina);

	/**
	 * UpdateAmmoCounter
	 * 탄약 카운터 업데이트
	 *
	 * @param CurrentAmmo - 현재 탄약
	 * @param MaxAmmo - 최대 탄약
	 * @param ReserveAmmo - 예비 탄약
	 */
	UFUNCTION(BlueprintImplementableEvent, Category = "HUD")
	void UpdateAmmoCounter(float CurrentAmmo, float MaxAmmo, float ReserveAmmo);

	/**
	 * ShowLowAmmoWarning
	 * 탄약 부족 경고 표시
	 *
	 * @param bShow - 표시 여부
	 */
	UFUNCTION(BlueprintImplementableEvent, Category = "HUD")
	void ShowLowAmmoWarning(bool bShow);

	/**
	 * ShowReloadPrompt
	 * 재장전 안내 표시
	 *
	 * @param bShow - 표시 여부
	 */
	UFUNCTION(BlueprintImplementableEvent, Category = "HUD")
	void ShowReloadPrompt(bool bShow);

protected:
	// ===================================================================
	// 속성 변경 콜백
	// ===================================================================

	/**
	 * OnHealthChanged
	 * Health 속성 변경 시 호출
	 */
	UFUNCTION()
	void OnHealthChanged(FGameplayAttribute Attribute, float NewValue, float OldValue);

	/**
	 * OnStaminaChanged
	 * Stamina 속성 변경 시 호출
	 */
	UFUNCTION()
	void OnStaminaChanged(FGameplayAttribute Attribute, float NewValue, float OldValue);

	/**
	 * OnAmmoChanged
	 * CurrentAmmo 속성 변경 시 호출
	 */
	UFUNCTION()
	void OnAmmoChanged(FGameplayAttribute Attribute, float NewValue, float OldValue);

	/**
	 * RefreshAllUI
	 * 모든 UI 요소를 현재 속성 값으로 갱신
	 */
	void RefreshAllUI();

	// ===================================================================
	// 캐릭터 참조
	// ===================================================================

	/** 연결된 캐릭터 */
	UPROPERTY(BlueprintReadOnly, Category = "HUD")
	TObjectPtr<AShooterCharacterBase> OwningCharacter;

	/** AbilitySystemComponent 캐시 */
	UPROPERTY()
	TObjectPtr<UShooterAbilitySystemComponent> AbilitySystemComponent;

	// ===================================================================
	// UI 설정
	// ===================================================================

	/**
	 * LowAmmoThreshold
	 * 탄약 부족 경고를 표시할 임계값 (0-1)
	 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HUD|Settings")
	float LowAmmoThreshold = 0.3f;
};
