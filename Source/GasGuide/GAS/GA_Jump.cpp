// Copyright Epic Games, Inc. All Rights Reserved.

#include "GA_Jump.h"
#include "AbilitySystemComponent.h"
#include "CharacterAttributeSet.h"
#include "GASGameplayEffectTypes.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"

UGA_Jump::UGA_Jump()
{
	// 어빌리티 기본 설정
	AbilityInputID = 3; // 예: 3번 입력에 바인딩
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::LocalPredicted;

	// 점프는 입력이 유지되는 동안 지속
	bRetriggerInstancedAbility = false;
}

bool UGA_Jump::CanActivateAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayTagContainer* SourceTags,
	const FGameplayTagContainer* TargetTags,
	OUT FGameplayTagContainer* OptionalRelevantTags) const
{
	if (!Super::CanActivateAbility(Handle, ActorInfo, SourceTags, TargetTags, OptionalRelevantTags))
	{
		return false;
	}

	// 캐릭터 정보 가져오기
	const ACharacter* Character = Cast<ACharacter>(ActorInfo->AvatarActor.Get());
	if (!Character)
	{
		return false;
	}

	// 땅에 있는지 체크 (공중에서는 점프 불가)
	if (!Character->CanJump())
	{
		return false;
	}

	// 스태미나 체크
	UAbilitySystemComponent* ASC = ActorInfo->AbilitySystemComponent.Get();
	if (!ASC)
	{
		return false;
	}

	const UCharacterAttributeSet* CharAttrSet = ASC->GetSet<UCharacterAttributeSet>();
	if (!CharAttrSet)
	{
		return false;
	}

	// 최소 스태미나 체크
	if (CharAttrSet->GetStamina() < MinStaminaToJump)
	{
		return false;
	}

	return true;
}

void UGA_Jump::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	if (!CommitAbility(Handle, ActorInfo, ActivationInfo))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	ACharacter* Character = GetCharacterFromActorInfo();
	if (!Character)
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	UAbilitySystemComponent* ASC = GetAbilitySystemComponentFromActorInfo();
	if (!ASC)
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	// 1. 스태미나 소모 (즉시)
	FGameplayEffectSpecHandle StaminaCostSpec = UGASGameplayEffectTypes::CreateStaminaCostEffect(
		ASC, StaminaCost, 0.01f); // 0.01초 지속 (거의 즉시)

	if (StaminaCostSpec.IsValid())
	{
		ASC->ApplyGameplayEffectSpecToSelf(*StaminaCostSpec.Data.Get());
	}

	// 2. 점프 실행
	Character->Jump();

	// 3. 착지 이벤트 바인딩
	Character->LandedDelegate.AddDynamic(this, &UGA_Jump::OnLanded);

	// 서버에서 로그 출력
	if (HasAuthority())
	{
		UE_LOG(LogTemp, Log, TEXT("Jump activated - Stamina cost: %.1f"), StaminaCost);
	}
}

void UGA_Jump::InputReleased(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo)
{
	// 점프 키를 떼면 상승 중단 (점프 높이 조절)
	ACharacter* Character = GetCharacterFromActorInfo();
	if (Character)
	{
		Character->StopJumping();
	}
}

void UGA_Jump::CancelAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	bool bReplicateCancelAbility)
{
	ACharacter* Character = GetCharacterFromActorInfo();
	if (Character)
	{
		Character->StopJumping();
		Character->LandedDelegate.RemoveDynamic(this, &UGA_Jump::OnLanded);
	}

	Super::CancelAbility(Handle, ActorInfo, ActivationInfo, bReplicateCancelAbility);
}

void UGA_Jump::OnLanded(const FHitResult& Hit)
{
	// 착지하면 어빌리티 종료
	ACharacter* Character = GetCharacterFromActorInfo();
	if (Character)
	{
		Character->LandedDelegate.RemoveDynamic(this, &UGA_Jump::OnLanded);
	}

	// 서버에서 로그 출력
	if (HasAuthority())
	{
		UE_LOG(LogTemp, Log, TEXT("Jump ended - Landed"));
	}

	EndAbility(GetCurrentAbilitySpecHandle(), GetCurrentActorInfo(), GetCurrentActivationInfo(), true, false);
}
