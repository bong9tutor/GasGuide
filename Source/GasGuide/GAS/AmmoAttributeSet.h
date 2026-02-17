// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "AbilitySystemComponent.h"
#include "AmmoAttributeSet.generated.h"

#define ATTRIBUTE_ACCESSORS(ClassName, PropertyName) \
	GAMEPLAYATTRIBUTE_PROPERTY_GETTER(ClassName, PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_GETTER(PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_SETTER(PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_INITTER(PropertyName)

/**
 * AmmoAttributeSet
 * 탄약 관련 속성(현재 탄약, 최대 탄약, 예비 탄약)을 관리하는 AttributeSet
 *
 * Shooter 게임의 탄약 시스템:
 * - CurrentAmmo: 현재 장전된 탄약 (실제 사격 시 소모)
 * - MaxAmmo: 한 번에 장전할 수 있는 최대 탄약
 * - ReserveAmmo: 예비 탄약 (재장전 시 CurrentAmmo로 이동)
 */
UCLASS()
class GASGUIDE_API UAmmoAttributeSet : public UAttributeSet
{
	GENERATED_BODY()

public:
	UAmmoAttributeSet();

	// AttributeSet 인터페이스
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue) override;
	virtual void PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data) override;

	// ===================================================================
	// 탄약(Ammo) 관련 속성
	// ===================================================================

	/**
	 * CurrentAmmo (현재 장전된 탄약)
	 * - 실제 사격 시 소모되는 탄약
	 * - 0이 되면 더 이상 사격 불가
	 * - 재장전 시 ReserveAmmo에서 충전
	 * - MaxAmmo를 초과할 수 없음
	 */
	UPROPERTY(BlueprintReadOnly, Category = "Attributes|Ammo", ReplicatedUsing = OnRep_CurrentAmmo)
	FGameplayAttributeData CurrentAmmo;
	ATTRIBUTE_ACCESSORS(UAmmoAttributeSet, CurrentAmmo)

	/**
	 * MaxAmmo (최대 장전 탄약)
	 * - 한 번에 장전할 수 있는 최대 탄약 수
	 * - 무기마다 다른 값을 가짐
	 * - 예: 권총 15발, 소총 30발
	 */
	UPROPERTY(BlueprintReadOnly, Category = "Attributes|Ammo", ReplicatedUsing = OnRep_MaxAmmo)
	FGameplayAttributeData MaxAmmo;
	ATTRIBUTE_ACCESSORS(UAmmoAttributeSet, MaxAmmo)

	/**
	 * ReserveAmmo (예비 탄약)
	 * - 재장전 시 사용되는 예비 탄약
	 * - 아이템 획득으로 증가
	 * - 재장전 시 감소하며 CurrentAmmo로 이동
	 * - 0이 되면 재장전 불가
	 */
	UPROPERTY(BlueprintReadOnly, Category = "Attributes|Ammo", ReplicatedUsing = OnRep_ReserveAmmo)
	FGameplayAttributeData ReserveAmmo;
	ATTRIBUTE_ACCESSORS(UAmmoAttributeSet, ReserveAmmo)

protected:
	// ===================================================================
	// 리플리케이션 콜백 함수들
	// ===================================================================

	UFUNCTION()
	virtual void OnRep_CurrentAmmo(const FGameplayAttributeData& OldCurrentAmmo);

	UFUNCTION()
	virtual void OnRep_MaxAmmo(const FGameplayAttributeData& OldMaxAmmo);

	UFUNCTION()
	virtual void OnRep_ReserveAmmo(const FGameplayAttributeData& OldReserveAmmo);

private:
	/**
	 * AdjustAttributeForMaxChange
	 * MaxAmmo가 변경될 때 CurrentAmmo를 비율에 맞춰 조정
	 */
	void AdjustAttributeForMaxChange(FGameplayAttributeData& AffectedAttribute,
		const FGameplayAttributeData& MaxAttribute,
		float NewMaxValue,
		const FGameplayAttribute& AffectedAttributeProperty);
};
