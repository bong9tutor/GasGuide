// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AbilitySystemInterface.h"
#include "GameplayTagContainer.h"
#include "ShooterCharacterBase.generated.h"

class UShooterAbilitySystemComponent;
class UCharacterAttributeSet;
class UCombatAttributeSet;
class UAmmoAttributeSet;
class UShooterGameplayAbility;
class UGameplayEffect;

/**
 * AShooterCharacterBase
 * GAS를 사용하는 모든 캐릭터의 베이스 클래스
 *
 * IAbilitySystemInterface를 구현하여 AbilitySystemComponent를 제공
 * 모든 AttributeSet을 소유하고 초기화
 */
UCLASS()
class GASGUIDE_API AShooterCharacterBase : public ACharacter, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	AShooterCharacterBase();

	// ===================================================================
	// AActor 인터페이스
	// ===================================================================

	virtual void PostInitializeComponents() override;
	virtual void BeginPlay() override;
	virtual void PossessedBy(AController* NewController) override;
	virtual void OnRep_PlayerState() override;

	// ===================================================================
	// IAbilitySystemInterface 구현
	// ===================================================================

	/**
	 * GetAbilitySystemComponent
	 * GAS가 사용하는 AbilitySystemComponent 반환
	 */
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

	// ===================================================================
	// GAS 컴포넌트 및 AttributeSet
	// ===================================================================

	/**
	 * AbilitySystemComponent
	 * 어빌리티와 속성을 관리하는 핵심 컴포넌트
	 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GAS", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UShooterAbilitySystemComponent> AbilitySystemComponent;

	/**
	 * CharacterAttributeSet
	 * 캐릭터 기본 속성 (Health, Stamina, MoveSpeed)
	 */
	UPROPERTY()
	TObjectPtr<UCharacterAttributeSet> CharacterAttributeSet;

	/**
	 * CombatAttributeSet
	 * 전투 속성 (AttackPower, Defense, Critical)
	 */
	UPROPERTY()
	TObjectPtr<UCombatAttributeSet> CombatAttributeSet;

	/**
	 * AmmoAttributeSet
	 * 탄약 속성 (CurrentAmmo, MaxAmmo, ReserveAmmo)
	 */
	UPROPERTY()
	TObjectPtr<UAmmoAttributeSet> AmmoAttributeSet;

	// ===================================================================
	// 기본 어빌리티 설정
	// ===================================================================

	/**
	 * DefaultAbilities
	 * 시작 시 자동으로 부여되는 어빌리티 목록
	 * 블루프린트에서 설정
	 */
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly, Category = "GAS|Abilities")
	TArray<TSubclassOf<UShooterGameplayAbility>> DefaultAbilities;

	/**
	 * StartupEffects
	 * 시작 시 자동으로 적용되는 GameplayEffect 목록
	 * 예: 패시브 스킬, 초기 버프 등
	 */
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly, Category = "GAS|Effects")
	TArray<TSubclassOf<UGameplayEffect>> StartupEffects;

	// ===================================================================
	// 속성 접근 함수
	// ===================================================================

	/**
	 * GetHealth
	 * 현재 체력 반환
	 */
	UFUNCTION(BlueprintPure, Category = "GAS|Attributes")
	float GetHealth() const;

	/**
	 * GetMaxHealth
	 * 최대 체력 반환
	 */
	UFUNCTION(BlueprintPure, Category = "GAS|Attributes")
	float GetMaxHealth() const;

	/**
	 * GetHealthPercent
	 * 체력 퍼센트 반환 (0-1)
	 */
	UFUNCTION(BlueprintPure, Category = "GAS|Attributes")
	float GetHealthPercent() const;

	/**
	 * GetStamina
	 * 현재 스태미나 반환
	 */
	UFUNCTION(BlueprintPure, Category = "GAS|Attributes")
	float GetStamina() const;

	/**
	 * GetMaxStamina
	 * 최대 스태미나 반환
	 */
	UFUNCTION(BlueprintPure, Category = "GAS|Attributes")
	float GetMaxStamina() const;

	/**
	 * GetStaminaPercent
	 * 스태미나 퍼센트 반환 (0-1)
	 */
	UFUNCTION(BlueprintPure, Category = "GAS|Attributes")
	float GetStaminaPercent() const;

	/**
	 * GetCurrentAmmo
	 * 현재 탄약 반환
	 */
	UFUNCTION(BlueprintPure, Category = "GAS|Attributes")
	float GetCurrentAmmo() const;

	/**
	 * GetMaxAmmo
	 * 최대 탄약 반환
	 */
	UFUNCTION(BlueprintPure, Category = "GAS|Attributes")
	float GetMaxAmmo() const;

	/**
	 * GetReserveAmmo
	 * 예비 탄약 반환
	 */
	UFUNCTION(BlueprintPure, Category = "GAS|Attributes")
	float GetReserveAmmo() const;

	// ===================================================================
	// 어빌리티 활성화 함수
	// ===================================================================

	/**
	 * ActivateAbilityByClass
	 * 특정 클래스의 어빌리티 활성화
	 * 블루프린트에서 호출 가능
	 */
	UFUNCTION(BlueprintCallable, Category = "GAS|Abilities")
	bool ActivateAbilityByClass(TSubclassOf<UShooterGameplayAbility> AbilityClass);

	/**
	 * IsAlive
	 * 생존 여부 확인 (Health > 0)
	 */
	UFUNCTION(BlueprintPure, Category = "GAS")
	bool IsAlive() const;

protected:
	// ===================================================================
	// GAS 초기화 함수
	// ===================================================================

	/**
	 * InitializeAbilitySystem
	 * AbilitySystemComponent 초기화
	 * 서버와 클라이언트에서 각각 호출 타이밍이 다름
	 */
	virtual void InitializeAbilitySystem();

	/**
	 * GiveDefaultAbilities
	 * 기본 어빌리티 부여
	 */
	virtual void GiveDefaultAbilities();

	/**
	 * ApplyStartupEffects
	 * 시작 효과 적용
	 */
	virtual void ApplyStartupEffects();

	/**
	 * BindAttributeChangeDelegates
	 * 속성 변경 델리게이트 바인딩
	 */
	virtual void BindAttributeChangeDelegates();

	/**
	 * OnHealthChanged
	 * Health 속성 변경 콜백
	 */
	UFUNCTION()
	virtual void OnHealthChanged(FGameplayAttribute Attribute, float NewValue, float OldValue);

	/**
	 * OnStaminaChanged
	 * Stamina 속성 변경 콜백
	 */
	UFUNCTION()
	virtual void OnStaminaChanged(FGameplayAttribute Attribute, float NewValue, float OldValue);

	/**
	 * OnAmmoChanged
	 * CurrentAmmo 속성 변경 콜백
	 */
	UFUNCTION()
	virtual void OnAmmoChanged(FGameplayAttribute Attribute, float NewValue, float OldValue);

	/**
	 * OnDeath
	 * 사망 처리
	 */
	virtual void OnDeath();

	/** ASC가 초기화되었는지 여부 */
	bool bAbilitySystemInitialized = false;
};
