// Copyright Epic Games, Inc. All Rights Reserved.

#include "AmmoAttributeSet.h"
#include "Net/UnrealNetwork.h"
#include "GameplayEffect.h"
#include "GameplayEffectExtension.h"

UAmmoAttributeSet::UAmmoAttributeSet()
{
	// 초기 탄약 값 설정 (소총 기준)
	InitCurrentAmmo(30.f);    // 초기 장전 탄약 30발
	InitMaxAmmo(30.f);        // 최대 장전 30발
	InitReserveAmmo(90.f);    // 예비 탄약 90발 (총 3회 재장전 가능)
}

void UAmmoAttributeSet::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	// 탄약 속성 복제 설정
	DOREPLIFETIME_CONDITION_NOTIFY(UAmmoAttributeSet, CurrentAmmo, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UAmmoAttributeSet, MaxAmmo, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UAmmoAttributeSet, ReserveAmmo, COND_None, REPNOTIFY_Always);
}

void UAmmoAttributeSet::PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue)
{
	Super::PreAttributeChange(Attribute, NewValue);

	// 속성 값 클램핑
	if (Attribute == GetCurrentAmmoAttribute())
	{
		// CurrentAmmo는 0과 MaxAmmo 사이로 제한
		NewValue = FMath::Clamp(NewValue, 0.f, GetMaxAmmo());
	}
	else if (Attribute == GetMaxAmmoAttribute())
	{
		// MaxAmmo는 최소 1 이상
		NewValue = FMath::Max(NewValue, 1.f);
	}
	else if (Attribute == GetReserveAmmoAttribute())
	{
		// ReserveAmmo는 최소 0 이상
		NewValue = FMath::Max(NewValue, 0.f);
	}
}

void UAmmoAttributeSet::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data)
{
	Super::PostGameplayEffectExecute(Data);

	// GameplayEffect 실행 컨텍스트 추출
	FGameplayEffectContextHandle Context = Data.EffectSpec.GetContext();
	UAbilitySystemComponent* SourceASC = Context.GetOriginalInstigatorAbilitySystemComponent();

	// 타겟 정보
	AActor* TargetActor = nullptr;
	if (Data.Target.AbilityActorInfo.IsValid() && Data.Target.AbilityActorInfo->AvatarActor.IsValid())
	{
		TargetActor = Data.Target.AbilityActorInfo->AvatarActor.Get();
	}

	// 각 속성에 대한 후처리
	if (Data.EvaluatedData.Attribute == GetCurrentAmmoAttribute())
	{
		// CurrentAmmo 클램핑
		SetCurrentAmmo(FMath::Clamp(GetCurrentAmmo(), 0.f, GetMaxAmmo()));

		// 탄약 소진 알림 (디버깅용)
		if (GetCurrentAmmo() <= 0.f && TargetActor)
		{
			UE_LOG(LogTemp, Log, TEXT("%s: CurrentAmmo depleted!"), *TargetActor->GetName());
		}
	}
	else if (Data.EvaluatedData.Attribute == GetMaxAmmoAttribute())
	{
		// MaxAmmo가 변경되면 CurrentAmmo도 비율에 맞춰 조정
		AdjustAttributeForMaxChange(CurrentAmmo, MaxAmmo, GetMaxAmmo(), GetCurrentAmmoAttribute());
	}
	else if (Data.EvaluatedData.Attribute == GetReserveAmmoAttribute())
	{
		// ReserveAmmo 클램핑
		SetReserveAmmo(FMath::Max(GetReserveAmmo(), 0.f));

		// 예비 탄약 소진 알림 (디버깅용)
		if (GetReserveAmmo() <= 0.f && TargetActor)
		{
			UE_LOG(LogTemp, Log, TEXT("%s: ReserveAmmo depleted!"), *TargetActor->GetName());
		}
	}
}

void UAmmoAttributeSet::OnRep_CurrentAmmo(const FGameplayAttributeData& OldCurrentAmmo)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAmmoAttributeSet, CurrentAmmo, OldCurrentAmmo);
}

void UAmmoAttributeSet::OnRep_MaxAmmo(const FGameplayAttributeData& OldMaxAmmo)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAmmoAttributeSet, MaxAmmo, OldMaxAmmo);
}

void UAmmoAttributeSet::OnRep_ReserveAmmo(const FGameplayAttributeData& OldReserveAmmo)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAmmoAttributeSet, ReserveAmmo, OldReserveAmmo);
}

void UAmmoAttributeSet::AdjustAttributeForMaxChange(FGameplayAttributeData& AffectedAttribute,
	const FGameplayAttributeData& MaxAttribute,
	float NewMaxValue,
	const FGameplayAttribute& AffectedAttributeProperty)
{
	UAbilitySystemComponent* ASC = GetOwningAbilitySystemComponent();
	if (!ASC)
	{
		return;
	}

	const float CurrentMaxValue = MaxAttribute.GetCurrentValue();
	if (!FMath::IsNearlyEqual(CurrentMaxValue, NewMaxValue) && CurrentMaxValue > 0.f)
	{
		// Max 값이 변경되었을 때, 현재 값을 비율에 맞춰 조정
		const float CurrentValue = AffectedAttribute.GetCurrentValue();
		const float NewDelta = (CurrentMaxValue > 0.f) ? (CurrentValue * NewMaxValue / CurrentMaxValue) - CurrentValue : NewMaxValue;

		ASC->ApplyModToAttributeUnsafe(AffectedAttributeProperty, EGameplayModOp::Additive, NewDelta);
	}
}
