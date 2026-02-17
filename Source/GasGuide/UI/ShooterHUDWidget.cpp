// Copyright Epic Games, Inc. All Rights Reserved.

#include "ShooterHUDWidget.h"
#include "Characters/ShooterCharacterBase.h"
#include "GAS/ShooterAbilitySystemComponent.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"

void UShooterHUDWidget::NativeConstruct()
{
	Super::NativeConstruct();

	// 자동으로 소유 캐릭터 찾기
	if (!OwningCharacter)
	{
		if (APlayerController* PC = GetOwningPlayer())
		{
			if (APawn* Pawn = PC->GetPawn())
			{
				if (AShooterCharacterBase* Character = Cast<AShooterCharacterBase>(Pawn))
				{
					InitializeWithCharacter(Character);
				}
			}
		}
	}
}

void UShooterHUDWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	// 주기적으로 UI 갱신 (속성 변경 델리게이트로도 처리하지만, 안전을 위해)
	// 실제 프로젝트에서는 델리게이트만 사용하는 것이 더 효율적
}

void UShooterHUDWidget::InitializeWithCharacter(AShooterCharacterBase* Character)
{
	if (!Character)
	{
		return;
	}

	OwningCharacter = Character;
	AbilitySystemComponent = Cast<UShooterAbilitySystemComponent>(Character->GetAbilitySystemComponent());

	if (!AbilitySystemComponent)
	{
		UE_LOG(LogTemp, Error, TEXT("ShooterHUDWidget: Failed to get AbilitySystemComponent from character"));
		return;
	}

	// 속성 변경 델리게이트 바인딩
	AbilitySystemComponent->HealthChangedDelegate.AddDynamic(this, &UShooterHUDWidget::OnHealthChanged);
	AbilitySystemComponent->StaminaChangedDelegate.AddDynamic(this, &UShooterHUDWidget::OnStaminaChanged);
	AbilitySystemComponent->AmmoChangedDelegate.AddDynamic(this, &UShooterHUDWidget::OnAmmoChanged);

	// 초기 UI 갱신
	RefreshAllUI();

	UE_LOG(LogTemp, Log, TEXT("ShooterHUDWidget: Initialized with character %s"), *Character->GetName());
}

void UShooterHUDWidget::OnHealthChanged(FGameplayAttribute Attribute, float NewValue, float OldValue)
{
	if (!OwningCharacter)
	{
		return;
	}

	// 체력바 업데이트
	float HealthPercent = OwningCharacter->GetHealthPercent();
	float CurrentHealth = OwningCharacter->GetHealth();
	float MaxHealth = OwningCharacter->GetMaxHealth();

	UpdateHealthBar(HealthPercent, CurrentHealth, MaxHealth);

	// 체력이 낮으면 화면 효과 등 추가 가능
	if (HealthPercent < 0.3f)
	{
		// TODO: 저체력 경고 효과
	}
}

void UShooterHUDWidget::OnStaminaChanged(FGameplayAttribute Attribute, float NewValue, float OldValue)
{
	if (!OwningCharacter)
	{
		return;
	}

	// 스태미나바 업데이트
	float StaminaPercent = OwningCharacter->GetStaminaPercent();
	float CurrentStamina = OwningCharacter->GetStamina();
	float MaxStamina = OwningCharacter->GetMaxStamina();

	UpdateStaminaBar(StaminaPercent, CurrentStamina, MaxStamina);
}

void UShooterHUDWidget::OnAmmoChanged(FGameplayAttribute Attribute, float NewValue, float OldValue)
{
	if (!OwningCharacter)
	{
		return;
	}

	// 탄약 카운터 업데이트
	float CurrentAmmo = OwningCharacter->GetCurrentAmmo();
	float MaxAmmo = OwningCharacter->GetMaxAmmo();
	float ReserveAmmo = OwningCharacter->GetReserveAmmo();

	UpdateAmmoCounter(CurrentAmmo, MaxAmmo, ReserveAmmo);

	// 탄약이 부족하면 경고 표시
	float AmmoPercent = MaxAmmo > 0.f ? CurrentAmmo / MaxAmmo : 0.f;
	if (AmmoPercent <= LowAmmoThreshold)
	{
		ShowLowAmmoWarning(true);
	}
	else
	{
		ShowLowAmmoWarning(false);
	}

	// 탄약이 0이면 재장전 안내 표시
	if (CurrentAmmo <= 0.f && ReserveAmmo > 0.f)
	{
		ShowReloadPrompt(true);
	}
	else
	{
		ShowReloadPrompt(false);
	}
}

void UShooterHUDWidget::RefreshAllUI()
{
	if (!OwningCharacter)
	{
		return;
	}

	// 모든 UI 요소를 현재 속성 값으로 갱신

	// Health
	float HealthPercent = OwningCharacter->GetHealthPercent();
	float CurrentHealth = OwningCharacter->GetHealth();
	float MaxHealth = OwningCharacter->GetMaxHealth();
	UpdateHealthBar(HealthPercent, CurrentHealth, MaxHealth);

	// Stamina
	float StaminaPercent = OwningCharacter->GetStaminaPercent();
	float CurrentStamina = OwningCharacter->GetStamina();
	float MaxStamina = OwningCharacter->GetMaxStamina();
	UpdateStaminaBar(StaminaPercent, CurrentStamina, MaxStamina);

	// Ammo
	float CurrentAmmo = OwningCharacter->GetCurrentAmmo();
	float MaxAmmo = OwningCharacter->GetMaxAmmo();
	float ReserveAmmo = OwningCharacter->GetReserveAmmo();
	UpdateAmmoCounter(CurrentAmmo, MaxAmmo, ReserveAmmo);

	// 경고 표시 초기화
	float AmmoPercent = MaxAmmo > 0.f ? CurrentAmmo / MaxAmmo : 0.f;
	ShowLowAmmoWarning(AmmoPercent <= LowAmmoThreshold);
	ShowReloadPrompt(CurrentAmmo <= 0.f && ReserveAmmo > 0.f);
}
