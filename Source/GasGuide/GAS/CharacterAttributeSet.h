// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "AbilitySystemComponent.h"
#include "CharacterAttributeSet.generated.h"

// 속성 접근 매크로 - Getter, Setter, Initter 함수를 자동으로 생성
// 예: ATTRIBUTE_ACCESSORS(UCharacterAttributeSet, Health)는
// GetHealth(), SetHealth(), InitHealth() 함수를 생성
#define ATTRIBUTE_ACCESSORS(ClassName, PropertyName) \
	GAMEPLAYATTRIBUTE_PROPERTY_GETTER(ClassName, PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_GETTER(PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_SETTER(PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_INITTER(PropertyName)

/**
 * CharacterAttributeSet
 * 캐릭터의 기본 속성(체력, 스태미나, 이동속도)을 관리하는 AttributeSet
 *
 * AttributeSet은 게임플레이 속성의 현재 값을 저장하고 관리합니다.
 * - Replication을 통해 서버-클라이언트 간 동기화
 * - PreAttributeChange와 PostGameplayEffectExecute에서 속성 값 검증
 * - 속성 변경 시 클램핑(최소/최대값 제한) 처리
 */
UCLASS()
class GASGUIDE_API UCharacterAttributeSet : public UAttributeSet
{
	GENERATED_BODY()

public:
	UCharacterAttributeSet();

	// AttributeSet 필수 오버라이드 함수들

	/**
	 * GetLifetimeReplicatedProps
	 * 네트워크로 복제할 속성들을 등록
	 * 서버의 속성 값이 변경되면 자동으로 클라이언트에 전달됨
	 */
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	/**
	 * PreAttributeChange
	 * 속성이 변경되기 직전에 호출되는 함수
	 * NewValue를 수정하여 최종 적용될 값을 조정할 수 있음
	 * 주의: 여기서는 BaseValue가 아닌 CurrentValue만 변경됨
	 */
	virtual void PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue) override;

	/**
	 * PostGameplayEffectExecute
	 * GameplayEffect가 실행된 후 호출되는 함수
	 * 최종 속성 값을 클램핑하고, 부가 효과(사망 처리 등)를 실행
	 */
	virtual void PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data) override;

	// ===================================================================
	// 체력(Health) 관련 속성
	// ===================================================================

	/**
	 * Health (현재 체력)
	 * - 캐릭터의 생존 상태를 나타냄
	 * - 0이 되면 사망 처리
	 * - 데미지를 받으면 감소, 힐을 받으면 증가
	 * - MaxHealth를 초과할 수 없음
	 */
	UPROPERTY(BlueprintReadOnly, Category = "Attributes|Health", ReplicatedUsing = OnRep_Health)
	FGameplayAttributeData Health;
	ATTRIBUTE_ACCESSORS(UCharacterAttributeSet, Health)

	/**
	 * MaxHealth (최대 체력)
	 * - Health가 가질 수 있는 최대값
	 * - 레벨업이나 장비로 증가 가능
	 */
	UPROPERTY(BlueprintReadOnly, Category = "Attributes|Health", ReplicatedUsing = OnRep_MaxHealth)
	FGameplayAttributeData MaxHealth;
	ATTRIBUTE_ACCESSORS(UCharacterAttributeSet, MaxHealth)

	// ===================================================================
	// 스태미나(Stamina) 관련 속성
	// ===================================================================

	/**
	 * Stamina (현재 스태미나)
	 * - 달리기, 점프 등의 행동에 소모됨
	 * - 0이 되면 해당 행동을 더 이상 수행할 수 없음
	 * - 시간이 지나면 자동으로 재생됨
	 */
	UPROPERTY(BlueprintReadOnly, Category = "Attributes|Stamina", ReplicatedUsing = OnRep_Stamina)
	FGameplayAttributeData Stamina;
	ATTRIBUTE_ACCESSORS(UCharacterAttributeSet, Stamina)

	/**
	 * MaxStamina (최대 스태미나)
	 * - Stamina가 가질 수 있는 최대값
	 */
	UPROPERTY(BlueprintReadOnly, Category = "Attributes|Stamina", ReplicatedUsing = OnRep_MaxStamina)
	FGameplayAttributeData MaxStamina;
	ATTRIBUTE_ACCESSORS(UCharacterAttributeSet, MaxStamina)

	// ===================================================================
	// 이동(Movement) 관련 속성
	// ===================================================================

	/**
	 * MoveSpeed (이동 속도)
	 * - 캐릭터의 기본 이동 속도
	 * - CharacterMovementComponent의 MaxWalkSpeed에 반영
	 * - 달리기, 조준 등의 상태에 따라 변경됨
	 */
	UPROPERTY(BlueprintReadOnly, Category = "Attributes|Movement", ReplicatedUsing = OnRep_MoveSpeed)
	FGameplayAttributeData MoveSpeed;
	ATTRIBUTE_ACCESSORS(UCharacterAttributeSet, MoveSpeed)

protected:
	// ===================================================================
	// 리플리케이션 콜백 함수들
	// ===================================================================
	// 속성이 복제될 때 호출되는 함수들
	// GAMEPLAYATTRIBUTE_REPNOTIFY 매크로를 사용하여 이전 값을 추적

	UFUNCTION()
	virtual void OnRep_Health(const FGameplayAttributeData& OldHealth);

	UFUNCTION()
	virtual void OnRep_MaxHealth(const FGameplayAttributeData& OldMaxHealth);

	UFUNCTION()
	virtual void OnRep_Stamina(const FGameplayAttributeData& OldStamina);

	UFUNCTION()
	virtual void OnRep_MaxStamina(const FGameplayAttributeData& OldMaxStamina);

	UFUNCTION()
	virtual void OnRep_MoveSpeed(const FGameplayAttributeData& OldMoveSpeed);

private:
	/**
	 * AdjustAttributeForMaxChange
	 * Max 속성이 변경될 때 현재 값을 비율에 맞춰 조정하는 헬퍼 함수
	 * 예: MaxHealth가 100에서 50으로 줄면, Health도 비율에 맞춰 조정
	 */
	void AdjustAttributeForMaxChange(FGameplayAttributeData& AffectedAttribute,
		const FGameplayAttributeData& MaxAttribute,
		float NewMaxValue,
		const FGameplayAttribute& AffectedAttributeProperty);
};
