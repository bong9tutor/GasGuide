// Copyright Epic Games, Inc. All Rights Reserved.

#include "CombatAttributeSet.h"
#include "Net/UnrealNetwork.h"
#include "GameplayEffect.h"
#include "GameplayEffectExtension.h"
#include "CharacterAttributeSet.h"

UCombatAttributeSet::UCombatAttributeSet()
{
	// 초기 전투 속성 값 설정
	InitAttackPower(10.f);         // 기본 공격력 10
	InitDefense(5.f);              // 기본 방어력 5
	InitCriticalChance(10.f);      // 기본 크리티컬 확률 10%
	InitCriticalDamage(1.5f);      // 기본 크리티컬 배율 150%
	InitDamage(0.f);               // 메타 속성은 0으로 시작
}

void UCombatAttributeSet::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	// 전투 속성 복제 설정
	// 메타 속성(Damage)은 복제하지 않음 (일시적 값이므로)
	DOREPLIFETIME_CONDITION_NOTIFY(UCombatAttributeSet, AttackPower, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UCombatAttributeSet, Defense, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UCombatAttributeSet, CriticalChance, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UCombatAttributeSet, CriticalDamage, COND_None, REPNOTIFY_Always);
}

void UCombatAttributeSet::PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue)
{
	Super::PreAttributeChange(Attribute, NewValue);

	// 속성 값 클램핑
	if (Attribute == GetAttackPowerAttribute())
	{
		// AttackPower는 최소 0 이상
		NewValue = FMath::Max(NewValue, 0.f);
	}
	else if (Attribute == GetDefenseAttribute())
	{
		// Defense는 최소 0 이상
		NewValue = FMath::Max(NewValue, 0.f);
	}
	else if (Attribute == GetCriticalChanceAttribute())
	{
		// CriticalChance는 0-100% 사이로 제한
		NewValue = FMath::Clamp(NewValue, 0.f, 100.f);
	}
	else if (Attribute == GetCriticalDamageAttribute())
	{
		// CriticalDamage는 최소 1.0 (100%) 이상
		NewValue = FMath::Max(NewValue, 1.f);
	}
}

void UCombatAttributeSet::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data)
{
	Super::PostGameplayEffectExecute(Data);

	// GameplayEffect 실행 컨텍스트 추출
	FGameplayEffectContextHandle Context = Data.EffectSpec.GetContext();
	UAbilitySystemComponent* SourceASC = Context.GetOriginalInstigatorAbilitySystemComponent();
	UAbilitySystemComponent* TargetASC = &Data.Target;

	// 타겟 정보
	AActor* TargetActor = nullptr;
	if (Data.Target.AbilityActorInfo.IsValid() && Data.Target.AbilityActorInfo->AvatarActor.IsValid())
	{
		TargetActor = Data.Target.AbilityActorInfo->AvatarActor.Get();
	}

	// 소스 정보
	AActor* SourceActor = nullptr;
	if (SourceASC && SourceASC->AbilityActorInfo.IsValid() && SourceASC->AbilityActorInfo->AvatarActor.IsValid())
	{
		SourceActor = SourceASC->AbilityActorInfo->AvatarActor.Get();
	}

	// Damage 메타 속성 처리
	if (Data.EvaluatedData.Attribute == GetDamageAttribute())
	{
		// 받은 데미지를 가져옴
		const float LocalDamage = GetDamage();
		SetDamage(0.f); // 메타 속성 초기화

		if (LocalDamage > 0.f)
		{
			// 실제 Health를 감소시킴
			// CharacterAttributeSet의 Health 속성을 찾아서 수정
			const UCharacterAttributeSet* CharAttrSet = TargetASC->GetSet<UCharacterAttributeSet>();
			if (CharAttrSet)
			{
				const FGameplayAttribute HealthAttribute = CharAttrSet->GetHealthAttribute();

				// Health 감소 적용
				TargetASC->ApplyModToAttribute(HealthAttribute, EGameplayModOp::Additive, -LocalDamage);

				// 로그 출력 (디버깅용)
				if (TargetActor && SourceActor)
				{
					UE_LOG(LogTemp, Log, TEXT("%s dealt %.2f damage to %s"),
						*SourceActor->GetName(), LocalDamage, *TargetActor->GetName());
				}
			}
		}
	}
	else if (Data.EvaluatedData.Attribute == GetAttackPowerAttribute())
	{
		// AttackPower 클램핑
		SetAttackPower(FMath::Max(GetAttackPower(), 0.f));
	}
	else if (Data.EvaluatedData.Attribute == GetDefenseAttribute())
	{
		// Defense 클램핑
		SetDefense(FMath::Max(GetDefense(), 0.f));
	}
	else if (Data.EvaluatedData.Attribute == GetCriticalChanceAttribute())
	{
		// CriticalChance 클램핑
		SetCriticalChance(FMath::Clamp(GetCriticalChance(), 0.f, 100.f));
	}
	else if (Data.EvaluatedData.Attribute == GetCriticalDamageAttribute())
	{
		// CriticalDamage 클램핑
		SetCriticalDamage(FMath::Max(GetCriticalDamage(), 1.f));
	}
}

void UCombatAttributeSet::OnRep_AttackPower(const FGameplayAttributeData& OldAttackPower)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UCombatAttributeSet, AttackPower, OldAttackPower);
}

void UCombatAttributeSet::OnRep_Defense(const FGameplayAttributeData& OldDefense)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UCombatAttributeSet, Defense, OldDefense);
}

void UCombatAttributeSet::OnRep_CriticalChance(const FGameplayAttributeData& OldCriticalChance)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UCombatAttributeSet, CriticalChance, OldCriticalChance);
}

void UCombatAttributeSet::OnRep_CriticalDamage(const FGameplayAttributeData& OldCriticalDamage)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UCombatAttributeSet, CriticalDamage, OldCriticalDamage);
}
