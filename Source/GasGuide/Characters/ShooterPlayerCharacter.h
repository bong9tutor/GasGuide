// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "ShooterCharacterBase.h"
#include "InputActionValue.h"
#include "ShooterPlayerCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UInputMappingContext;
class UInputAction;

/**
 * AShooterPlayerCharacter
 * 플레이어가 조종하는 캐릭터
 *
 * 기능:
 * - Enhanced Input System 사용
 * - 카메라 및 SpringArm 설정
 * - 입력에 따른 어빌리티 활성화
 */
UCLASS()
class GASGUIDE_API AShooterPlayerCharacter : public AShooterCharacterBase
{
	GENERATED_BODY()

public:
	AShooterPlayerCharacter();

	// ===================================================================
	// AActor 인터페이스
	// ===================================================================

	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	virtual void PossessedBy(AController* NewController) override;

	// ===================================================================
	// 카메라 컴포넌트
	// ===================================================================

	/**
	 * SpringArmComponent
	 * 카메라를 캐릭터로부터 일정 거리에 배치
	 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	TObjectPtr<USpringArmComponent> SpringArmComponent;

	/**
	 * CameraComponent
	 * 플레이어 시점 카메라
	 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	TObjectPtr<UCameraComponent> CameraComponent;

	// ===================================================================
	// Enhanced Input System
	// ===================================================================

	/**
	 * DefaultMappingContext
	 * 기본 입력 매핑 컨텍스트
	 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputMappingContext> DefaultMappingContext;

	/**
	 * MoveAction
	 * 이동 입력 액션 (WASD)
	 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> MoveAction;

	/**
	 * LookAction
	 * 시점 회전 입력 액션 (마우스)
	 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> LookAction;

	/**
	 * JumpAction
	 * 점프 입력 액션 (Space)
	 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> JumpAction;

	/**
	 * SprintAction
	 * 달리기 입력 액션 (Shift)
	 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> SprintAction;

	/**
	 * ShootAction
	 * 사격 입력 액션 (마우스 좌클릭)
	 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> ShootAction;

	/**
	 * AimAction
	 * 조준 입력 액션 (마우스 우클릭)
	 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> AimAction;

	/**
	 * ReloadAction
	 * 재장전 입력 액션 (R)
	 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> ReloadAction;

protected:
	// ===================================================================
	// 입력 핸들러
	// ===================================================================

	/**
	 * Move
	 * 이동 입력 처리
	 */
	void Move(const FInputActionValue& Value);

	/**
	 * Look
	 * 시점 회전 입력 처리
	 */
	void Look(const FInputActionValue& Value);

	/**
	 * JumpPressed
	 * 점프 키 눌림
	 */
	void JumpPressed();

	/**
	 * JumpReleased
	 * 점프 키 뗌
	 */
	void JumpReleased();

	/**
	 * SprintPressed
	 * 달리기 키 눌림
	 */
	void SprintPressed();

	/**
	 * SprintReleased
	 * 달리기 키 뗌
	 */
	void SprintReleased();

	/**
	 * ShootPressed
	 * 사격 키 눌림
	 */
	void ShootPressed();

	/**
	 * AimPressed
	 * 조준 키 눌림
	 */
	void AimPressed();

	/**
	 * AimReleased
	 * 조준 키 뗌
	 */
	void AimReleased();

	/**
	 * ReloadPressed
	 * 재장전 키 눌림
	 */
	void ReloadPressed();
};
