// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "ShooterGameplayAbility.generated.h"

/**
 * UShooterGameplayAbility
 * 모든 Shooter 게임 어빌리티의 베이스 클래스
 *
 * GameplayAbility는 캐릭터가 수행할 수 있는 행동(스킬, 공격, 이동 등)을 정의합니다.
 * 어빌리티의 생명주기:
 * 1. CanActivateAbility: 활성화 가능 여부 체크
 * 2. ActivateAbility: 어빌리티 시작
 * 3. CommitAbility: 코스트(비용) 지불 및 쿨다운 시작
 * 4. EndAbility: 어빌리티 종료
 */
UCLASS()
class GASGUIDE_API UShooterGameplayAbility : public UGameplayAbility
{
	GENERATED_BODY()

public:
	UShooterGameplayAbility();

	// ===================================================================
	// GameplayAbility 오버라이드
	// ===================================================================

	/**
	 * CanActivateAbility
	 * 어빌리티를 활성화할 수 있는지 체크
	 * 여기서 비용, 쿨다운, 태그 등을 검사
	 */
	virtual bool CanActivateAbility(const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayTagContainer* SourceTags = nullptr,
		const FGameplayTagContainer* TargetTags = nullptr,
		OUT FGameplayTagContainer* OptionalRelevantTags = nullptr) const override;

	/**
	 * OnAvatarSet
	 * 어빌리티가 캐릭터에 할당될 때 호출
	 */
	virtual void OnAvatarSet(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec) override;

	// ===================================================================
	// 어빌리티 설정
	// ===================================================================

	/**
	 * AbilityInputID
	 * 입력과 연결하기 위한 ID
	 * 입력 바인딩 시 사용됨
	 */
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Ability")
	int32 AbilityInputID = 0;

	/**
	 * bActivateOnInput
	 * true면 입력 시 자동으로 어빌리티 활성화
	 * false면 수동으로 TryActivateAbility 호출 필요
	 */
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Ability")
	bool bActivateOnInput = true;

	/**
	 * bActivateOnGranted
	 * true면 어빌리티가 부여될 때 자동으로 활성화
	 * 예: 패시브 스킬
	 */
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Ability")
	bool bActivateOnGranted = false;

protected:
	// ===================================================================
	// 헬퍼 함수들
	// ===================================================================

	/**
	 * GetCharacterFromActorInfo
	 * ActorInfo에서 ACharacter 포인터를 안전하게 가져옴
	 */
	UFUNCTION(BlueprintCallable, Category = "Ability")
	ACharacter* GetCharacterFromActorInfo() const;

	/**
	 * GetAbilitySystemComponentFromActorInfo
	 * ActorInfo에서 AbilitySystemComponent 포인터를 안전하게 가져옴
	 * (부모 클래스에서 이미 UFUNCTION으로 선언됨)
	 */
	UAbilitySystemComponent* GetAbilitySystemComponentFromActorInfo() const;

	/**
	 * GetAttributeValue
	 * 특정 속성의 현재 값을 가져옴
	 *
	 * @param Attribute - 가져올 속성
	 * @param bSuccessfullyFoundAttribute - 속성을 찾았는지 여부
	 * @return 속성의 현재 값
	 */
	UFUNCTION(BlueprintPure, Category = "Ability")
	float GetAttributeValue(FGameplayAttribute Attribute, bool& bSuccessfullyFoundAttribute) const;

	/**
	 * IsLocallyControlled
	 * 로컬에서 제어되는 캐릭터인지 확인
	 * 네트워크 게임에서 클라이언트 전용 로직 실행 시 사용
	 * (부모 클래스에서 이미 UFUNCTION으로 선언됨)
	 */
	bool IsLocallyControlled() const;

	/**
	 * HasAuthority
	 * 서버 권한이 있는지 확인
	 * 네트워크 게임에서 서버 전용 로직 실행 시 사용
	 */
	UFUNCTION(BlueprintPure, Category = "Ability")
	bool HasAuthority() const;
};
