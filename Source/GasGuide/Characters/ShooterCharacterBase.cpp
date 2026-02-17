// Copyright Epic Games, Inc. All Rights Reserved.

#include "ShooterCharacterBase.h"
#include "ShooterAbilitySystemComponent.h"
#include "CharacterAttributeSet.h"
#include "CombatAttributeSet.h"
#include "AmmoAttributeSet.h"
#include "ShooterGameplayAbility.h"
#include "GameFramework/CharacterMovementComponent.h"

AShooterCharacterBase::AShooterCharacterBase()
{
	PrimaryActorTick.bCanEverTick = false;

	// AbilitySystemComponent 생성
	AbilitySystemComponent = CreateDefaultSubobject<UShooterAbilitySystemComponent>(TEXT("AbilitySystemComponent"));
	AbilitySystemComponent->SetIsReplicated(true);
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);

	// AttributeSet 생성
	CharacterAttributeSet = CreateDefaultSubobject<UCharacterAttributeSet>(TEXT("CharacterAttributeSet"));
	CombatAttributeSet = CreateDefaultSubobject<UCombatAttributeSet>(TEXT("CombatAttributeSet"));
	AmmoAttributeSet = CreateDefaultSubobject<UAmmoAttributeSet>(TEXT("AmmoAttributeSet"));
}

void AShooterCharacterBase::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	// AttributeSet을 AbilitySystemComponent에 등록
	if (AbilitySystemComponent)
	{
		AbilitySystemComponent->AddSpawnedAttribute(CharacterAttributeSet);
		AbilitySystemComponent->AddSpawnedAttribute(CombatAttributeSet);
		AbilitySystemComponent->AddSpawnedAttribute(AmmoAttributeSet);
	}
}

void AShooterCharacterBase::BeginPlay()
{
	Super::BeginPlay();
}

void AShooterCharacterBase::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	// 서버에서 ASC 초기화
	if (AbilitySystemComponent)
	{
		AbilitySystemComponent->InitAbilityActorInfo(this, this);
		InitializeAbilitySystem();
	}
}

void AShooterCharacterBase::OnRep_PlayerState()
{
	Super::OnRep_PlayerState();

	// 클라이언트에서 ASC 초기화
	if (AbilitySystemComponent)
	{
		AbilitySystemComponent->InitAbilityActorInfo(this, this);
		InitializeAbilitySystem();
	}
}

UAbilitySystemComponent* AShooterCharacterBase::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

void AShooterCharacterBase::InitializeAbilitySystem()
{
	if (bAbilitySystemInitialized || !AbilitySystemComponent)
	{
		return;
	}

	// 속성 변경 델리게이트 바인딩
	BindAttributeChangeDelegates();

	// 서버에서만 어빌리티와 효과 부여
	if (HasAuthority())
	{
		GiveDefaultAbilities();
		ApplyStartupEffects();
	}

	bAbilitySystemInitialized = true;

	UE_LOG(LogTemp, Log, TEXT("%s: AbilitySystem initialized"), *GetName());
}

void AShooterCharacterBase::GiveDefaultAbilities()
{
	if (!HasAuthority() || !AbilitySystemComponent)
	{
		return;
	}

	// 기본 어빌리티 부여
	AbilitySystemComponent->GiveAbilities(DefaultAbilities);

	UE_LOG(LogTemp, Log, TEXT("%s: Granted %d default abilities"), *GetName(), DefaultAbilities.Num());
}

void AShooterCharacterBase::ApplyStartupEffects()
{
	if (!HasAuthority() || !AbilitySystemComponent)
	{
		return;
	}

	// 시작 효과 적용
	for (TSubclassOf<UGameplayEffect> EffectClass : StartupEffects)
	{
		if (EffectClass)
		{
			AbilitySystemComponent->ApplyGameplayEffectToSelf(EffectClass, 1.f);
		}
	}

	UE_LOG(LogTemp, Log, TEXT("%s: Applied %d startup effects"), *GetName(), StartupEffects.Num());
}

void AShooterCharacterBase::BindAttributeChangeDelegates()
{
	if (!AbilitySystemComponent)
	{
		return;
	}

	// ShooterAbilitySystemComponent의 델리게이트 바인딩
	AbilitySystemComponent->HealthChangedDelegate.AddDynamic(this, &AShooterCharacterBase::OnHealthChanged);
	AbilitySystemComponent->StaminaChangedDelegate.AddDynamic(this, &AShooterCharacterBase::OnStaminaChanged);
	AbilitySystemComponent->AmmoChangedDelegate.AddDynamic(this, &AShooterCharacterBase::OnAmmoChanged);

	// AttributeChangeCallback 초기화
	AbilitySystemComponent->InitializeAttributeChangeCallbacks();
}

void AShooterCharacterBase::OnHealthChanged(FGameplayAttribute Attribute, float NewValue, float OldValue)
{
	// Health가 0 이하로 떨어지면 사망 처리
	if (NewValue <= 0.f && OldValue > 0.f)
	{
		OnDeath();
	}

	UE_LOG(LogTemp, Log, TEXT("%s: Health changed from %.1f to %.1f"), *GetName(), OldValue, NewValue);
}

void AShooterCharacterBase::OnStaminaChanged(FGameplayAttribute Attribute, float NewValue, float OldValue)
{
	// 스태미나 변경 시 필요한 로직 (예: UI 업데이트)
}

void AShooterCharacterBase::OnAmmoChanged(FGameplayAttribute Attribute, float NewValue, float OldValue)
{
	// 탄약 변경 시 필요한 로직 (예: UI 업데이트, 자동 재장전)
}

void AShooterCharacterBase::OnDeath()
{
	// 사망 처리
	if (AbilitySystemComponent)
	{
		// 모든 어빌리티 취소
		AbilitySystemComponent->CancelAllAbilities();

		// 사망 태그 추가 (GameplayTag 설정 후 활성화)
		// FGameplayTag DeadTag = FGameplayTag::RequestGameplayTag("State.Dead");
		// AbilitySystemComponent->AddLooseGameplayTag(DeadTag);
	}

	// 캐릭터 비활성화
	if (GetCharacterMovement())
	{
		GetCharacterMovement()->DisableMovement();
	}

	// 콜리전 비활성화
	SetActorEnableCollision(false);

	UE_LOG(LogTemp, Warning, TEXT("%s has died!"), *GetName());
}

bool AShooterCharacterBase::ActivateAbilityByClass(TSubclassOf<UShooterGameplayAbility> AbilityClass)
{
	if (!AbilitySystemComponent)
	{
		return false;
	}

	return AbilitySystemComponent->TryActivateAbilityByClass(AbilityClass);
}

bool AShooterCharacterBase::IsAlive() const
{
	return GetHealth() > 0.f;
}

// ===================================================================
// 속성 접근 함수 구현
// ===================================================================

float AShooterCharacterBase::GetHealth() const
{
	return CharacterAttributeSet ? CharacterAttributeSet->GetHealth() : 0.f;
}

float AShooterCharacterBase::GetMaxHealth() const
{
	return CharacterAttributeSet ? CharacterAttributeSet->GetMaxHealth() : 0.f;
}

float AShooterCharacterBase::GetHealthPercent() const
{
	float MaxHP = GetMaxHealth();
	return MaxHP > 0.f ? GetHealth() / MaxHP : 0.f;
}

float AShooterCharacterBase::GetStamina() const
{
	return CharacterAttributeSet ? CharacterAttributeSet->GetStamina() : 0.f;
}

float AShooterCharacterBase::GetMaxStamina() const
{
	return CharacterAttributeSet ? CharacterAttributeSet->GetMaxStamina() : 0.f;
}

float AShooterCharacterBase::GetStaminaPercent() const
{
	float MaxStam = GetMaxStamina();
	return MaxStam > 0.f ? GetStamina() / MaxStam : 0.f;
}

float AShooterCharacterBase::GetCurrentAmmo() const
{
	return AmmoAttributeSet ? AmmoAttributeSet->GetCurrentAmmo() : 0.f;
}

float AShooterCharacterBase::GetMaxAmmo() const
{
	return AmmoAttributeSet ? AmmoAttributeSet->GetMaxAmmo() : 0.f;
}

float AShooterCharacterBase::GetReserveAmmo() const
{
	return AmmoAttributeSet ? AmmoAttributeSet->GetReserveAmmo() : 0.f;
}
