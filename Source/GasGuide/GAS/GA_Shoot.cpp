// Copyright Epic Games, Inc. All Rights Reserved.

#include "GA_Shoot.h"
#include "AbilitySystemComponent.h"
#include "AmmoAttributeSet.h"
#include "CombatAttributeSet.h"
#include "GASGameplayEffectTypes.h"
#include "GameFramework/Character.h"
#include "Camera/CameraComponent.h"
#include "Kismet/KismetMathLibrary.h"
#include "DrawDebugHelpers.h"

UGA_Shoot::UGA_Shoot()
{
	// 어빌리티 기본 설정
	AbilityInputID = 1; // 예: 1번 입력에 바인딩 (마우스 좌클릭)
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::LocalPredicted;
}

bool UGA_Shoot::CanActivateAbility(const FGameplayAbilitySpecHandle Handle,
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

	// 탄약이 충분한지 체크
	if (AmmoAttrSet->GetCurrentAmmo() < AmmoConsumption)
	{
		return false;
	}

	return true;
}

void UGA_Shoot::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	if (!CommitAbility(Handle, ActorInfo, ActivationInfo))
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

	// 1. 탄약 소모
	FGameplayEffectSpecHandle AmmoSpec = UGASGameplayEffectTypes::CreateAmmoConsumptionEffect(
		ASC, AmmoConsumption);

	if (AmmoSpec.IsValid())
	{
		ASC->ApplyGameplayEffectSpecToSelf(*AmmoSpec.Data.Get());
	}

	// 2. 라인 트레이스로 타겟 감지
	FHitResult HitResult;
	bool bHit = PerformLineTrace(HitResult);

	if (bHit && HitResult.GetActor())
	{
		// 3. 데미지 계산 (크리티컬 포함)
		bool bIsCritical = false;
		float FinalDamage = CalculateDamage(bIsCritical);

		// 4. 타겟에게 데미지 적용
		ApplyDamageToTarget(HitResult.GetActor(), FinalDamage);

		// 서버에서 로그 출력
		if (HasAuthority())
		{
			UE_LOG(LogTemp, Log, TEXT("Shot hit %s - Damage: %.1f, Critical: %s"),
				*HitResult.GetActor()->GetName(), FinalDamage, bIsCritical ? TEXT("Yes") : TEXT("No"));
		}
	}
	else
	{
		// 빗나감
		if (HasAuthority())
		{
			UE_LOG(LogTemp, Log, TEXT("Shot missed"));
		}
	}

	// 5. 어빌리티 종료 (즉시)
	EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
}

bool UGA_Shoot::PerformLineTrace(FHitResult& OutHitResult)
{
	ACharacter* Character = GetCharacterFromActorInfo();
	if (!Character)
	{
		return false;
	}

	// 라인 트레이스 시작점과 방향
	FVector StartLocation = GetMuzzleLocation();
	FVector Direction = GetMuzzleDirection();
	FVector EndLocation = StartLocation + (Direction * WeaponRange);

	// 콜리전 쿼리 파라미터 설정
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(Character); // 자신은 무시
	QueryParams.bTraceComplex = false;

	// 라인 트레이스 실행
	bool bHit = GetWorld()->LineTraceSingleByChannel(
		OutHitResult,
		StartLocation,
		EndLocation,
		ECC_Visibility,
		QueryParams
	);

	// 디버그 드로우 (에디터에서만)
#if WITH_EDITOR
	if (IsLocallyControlled())
	{
		DrawDebugLine(
			GetWorld(),
			StartLocation,
			bHit ? OutHitResult.Location : EndLocation,
			bHit ? FColor::Red : FColor::Green,
			false,
			2.0f,
			0,
			1.0f
		);

		if (bHit)
		{
			DrawDebugSphere(
				GetWorld(),
				OutHitResult.Location,
				10.f,
				12,
				FColor::Red,
				false,
				2.0f
			);
		}
	}
#endif

	return bHit;
}

void UGA_Shoot::ApplyDamageToTarget(AActor* Target, float Damage)
{
	if (!Target)
	{
		return;
	}

	UAbilitySystemComponent* SourceASC = GetAbilitySystemComponentFromActorInfo();
	UAbilitySystemComponent* TargetASC = Target->FindComponentByClass<UAbilitySystemComponent>();

	if (!SourceASC || !TargetASC)
	{
		return;
	}

	// 데미지 GameplayEffect 생성 및 적용
	FGameplayEffectSpecHandle DamageSpec = UGASGameplayEffectTypes::CreateInstantDamageEffect(
		SourceASC, Damage);

	if (DamageSpec.IsValid())
	{
		SourceASC->ApplyGameplayEffectSpecToTarget(*DamageSpec.Data.Get(), TargetASC);
	}
}

float UGA_Shoot::CalculateDamage(bool& bOutIsCritical)
{
	UAbilitySystemComponent* ASC = GetAbilitySystemComponentFromActorInfo();
	if (!ASC)
	{
		bOutIsCritical = false;
		return BaseDamage;
	}

	// CombatAttributeSet에서 공격 속성 가져오기
	const UCombatAttributeSet* CombatAttrSet = ASC->GetSet<UCombatAttributeSet>();
	if (!CombatAttrSet)
	{
		bOutIsCritical = false;
		return BaseDamage;
	}

	// 기본 데미지 = BaseDamage * AttackPower
	float FinalDamage = BaseDamage * CombatAttrSet->GetAttackPower();

	// 크리티컬 확률 체크
	float CritChance = CombatAttrSet->GetCriticalChance();
	float RandomValue = FMath::FRandRange(0.f, 100.f);

	if (RandomValue <= CritChance)
	{
		// 크리티컬 발동!
		bOutIsCritical = true;
		FinalDamage *= CombatAttrSet->GetCriticalDamage();
	}
	else
	{
		bOutIsCritical = false;
	}

	return FinalDamage;
}

FVector UGA_Shoot::GetMuzzleLocation() const
{
	ACharacter* Character = GetCharacterFromActorInfo();
	if (!Character)
	{
		return FVector::ZeroVector;
	}

	// 카메라 위치를 총구 위치로 사용
	// 실제 프로젝트에서는 무기 소켓 위치를 사용해야 함
	UCameraComponent* Camera = Character->FindComponentByClass<UCameraComponent>();
	if (Camera)
	{
		return Camera->GetComponentLocation();
	}

	// 카메라가 없으면 캐릭터 눈 높이 사용
	return Character->GetActorLocation() + FVector(0.f, 0.f, 60.f);
}

FVector UGA_Shoot::GetMuzzleDirection() const
{
	ACharacter* Character = GetCharacterFromActorInfo();
	if (!Character)
	{
		return FVector::ForwardVector;
	}

	// 카메라 방향을 기준으로 함
	UCameraComponent* Camera = Character->FindComponentByClass<UCameraComponent>();
	FVector BaseDirection = Camera ? Camera->GetForwardVector() : Character->GetActorForwardVector();

	// 탄 퍼짐 적용
	if (bUseSpread && SpreadAngle > 0.f)
	{
		// 랜덤한 각도로 퍼트림
		FRotator Spread = FRotator(
			FMath::FRandRange(-SpreadAngle, SpreadAngle),
			FMath::FRandRange(-SpreadAngle, SpreadAngle),
			0.f
		);

		FRotator BaseRotation = BaseDirection.Rotation();
		FRotator FinalRotation = BaseRotation + Spread;

		return FinalRotation.Vector();
	}

	return BaseDirection;
}
