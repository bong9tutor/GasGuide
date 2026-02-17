// Copyright Epic Games, Inc. All Rights Reserved.

#include "GA_Reload.h"
#include "AbilitySystemComponent.h"
#include "AmmoAttributeSet.h"
#include "GASGameplayEffectTypes.h"
#include "GameFramework/Character.h"
#include "TimerManager.h"

UGA_Reload::UGA_Reload()
{
	AbilityInputID = 4; // 예: 4번 입력에 바인딩 (R 키)
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::LocalPredicted;
}

bool UGA_Reload::CanActivateAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayTagContainer* SourceTags,
	const FGameplayTagContainer* TargetTags,
	OUT FGameplayTagContainer* OptionalRelevantTags) const
{
	if (!Super::CanActivateAbility(Handle, ActorInfo, SourceTags, TargetTags, OptionalRelevantTags))
	{
		return false;
	}

	// 탄약 체크
	UAbilitySystemComponent* ASC = ActorInfo->AbilitySystemComponent.Get();
	if (!ASC)
	{
		return false;
	}

	const UAmmoAttributeSet* AmmoAttrSet = ASC->GetSet<UAmmoAttributeSet>();
	if (!AmmoAttrSet)
	{
		return false;
	}

	// 이미 탄약이 가득 찼으면 재장전 불필요
	if (AmmoAttrSet->GetCurrentAmmo() >= AmmoAttrSet->GetMaxAmmo())
	{
		return false;
	}

	// 예비 탄약이 없으면 재장전 불가
	if (AmmoAttrSet->GetReserveAmmo() <= 0.f)
	{
		return false;
	}

	return true;
}

void UGA_Reload::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	if (!CommitAbility(Handle, ActorInfo, ActivationInfo))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	// 재장전 애니메이션 재생 (있으면)
	if (ReloadMontage)
	{
		ACharacter* Character = GetCharacterFromActorInfo();
		if (Character && Character->GetMesh())
		{
			UAnimInstance* AnimInstance = Character->GetMesh()->GetAnimInstance();
			if (AnimInstance)
			{
				AnimInstance->Montage_Play(ReloadMontage);

				// 몽타주 완료/취소 콜백 바인딩
				FOnMontageEnded MontageEndDelegate;
				MontageEndDelegate.BindUObject(this, &UGA_Reload::OnMontageCompleted);
				AnimInstance->Montage_SetEndDelegate(MontageEndDelegate, ReloadMontage);
			}
		}
	}

	// 타이머로 재장전 완료 예약
	if (GetWorld())
	{
		GetWorld()->GetTimerManager().SetTimer(
			ReloadTimerHandle,
			this,
			&UGA_Reload::CompleteReload,
			ReloadDuration,
			false
		);
	}

	// 서버에서 로그 출력
	if (HasAuthority())
	{
		UE_LOG(LogTemp, Log, TEXT("Reload started - Duration: %.2fs"), ReloadDuration);
	}
}

void UGA_Reload::CompleteReload()
{
	UAbilitySystemComponent* ASC = GetAbilitySystemComponentFromActorInfo();
	if (!ASC)
	{
		EndAbility(GetCurrentAbilitySpecHandle(), GetCurrentActorInfo(), GetCurrentActivationInfo(), true, true);
		return;
	}

	const UAmmoAttributeSet* AmmoAttrSet = ASC->GetSet<UAmmoAttributeSet>();
	if (!AmmoAttrSet)
	{
		EndAbility(GetCurrentAbilitySpecHandle(), GetCurrentActorInfo(), GetCurrentActivationInfo(), true, true);
		return;
	}

	// 재장전할 탄약 양 계산
	float CurrentAmmo = AmmoAttrSet->GetCurrentAmmo();
	float MaxAmmo = AmmoAttrSet->GetMaxAmmo();
	float ReserveAmmo = AmmoAttrSet->GetReserveAmmo();

	float AmmoNeeded = MaxAmmo - CurrentAmmo; // 필요한 탄약
	float AmmoToReload = FMath::Min(AmmoNeeded, ReserveAmmo); // 실제 재장전할 양

	// 재장전 GameplayEffect 적용
	FGameplayEffectSpecHandle ReloadSpec = UGASGameplayEffectTypes::CreateReloadEffect(
		ASC, AmmoToReload);

	if (ReloadSpec.IsValid())
	{
		ASC->ApplyGameplayEffectSpecToSelf(*ReloadSpec.Data.Get());
	}

	// 서버에서 로그 출력
	if (HasAuthority())
	{
		UE_LOG(LogTemp, Log, TEXT("Reload completed - Ammo reloaded: %.0f"), AmmoToReload);
	}

	// 어빌리티 종료
	EndAbility(GetCurrentAbilitySpecHandle(), GetCurrentActorInfo(), GetCurrentActivationInfo(), true, false);
}

void UGA_Reload::OnMontageCompleted(UAnimMontage* Montage, bool bInterrupted)
{
	// 몽타주가 취소되면 재장전도 취소
	if (bInterrupted)
	{
		if (GetWorld())
		{
			GetWorld()->GetTimerManager().ClearTimer(ReloadTimerHandle);
		}
		CancelAbility(GetCurrentAbilitySpecHandle(), GetCurrentActorInfo(), GetCurrentActivationInfo(), true);
	}
}

void UGA_Reload::OnMontageCancelled(UAnimMontage* Montage, bool bInterrupted)
{
	// 몽타주가 취소되면 재장전도 취소
	if (GetWorld())
	{
		GetWorld()->GetTimerManager().ClearTimer(ReloadTimerHandle);
	}

	CancelAbility(GetCurrentAbilitySpecHandle(), GetCurrentActorInfo(), GetCurrentActivationInfo(), true);
}
