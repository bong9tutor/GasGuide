# GAS ThirdPerson Shooter 프로젝트 가이드

Unreal Engine C++로 Gameplay Ability System(GAS)을 학습하기 위한 ThirdPerson Shooter 프로젝트입니다.

## 📁 프로젝트 구조

```
Source/GasGuide/
├── GAS/                              # GAS 관련 코드
│   ├── CharacterAttributeSet.h/cpp   # 캐릭터 기본 속성
│   ├── CombatAttributeSet.h/cpp      # 전투 속성
│   ├── AmmoAttributeSet.h/cpp        # 탄약 속성
│   ├── GASGameplayEffectTypes.h/cpp  # GameplayEffect 헬퍼
│   ├── ShooterGameplayAbility.h/cpp  # 어빌리티 베이스 클래스
│   ├── GA_Sprint.h/cpp               # 달리기 어빌리티
│   ├── GA_Jump.h/cpp                 # 점프 어빌리티
│   ├── GA_Shoot.h/cpp                # 사격 어빌리티
│   ├── GA_Reload.h/cpp               # 재장전 어빌리티
│   ├── GA_Aim.h/cpp                  # 조준 어빌리티
│   └── ShooterAbilitySystemComponent.h/cpp
│
├── Characters/                       # 캐릭터 클래스
│   ├── ShooterCharacterBase.h/cpp    # 캐릭터 베이스
│   └── ShooterPlayerCharacter.h/cpp  # 플레이어 캐릭터
│
└── UI/                               # UI 클래스
    └── ShooterHUDWidget.h/cpp        # HUD 위젯

Config/
└── DefaultGameplayTags.ini           # GameplayTags 정의
```

## 🎯 핵심 GAS 개념

### 1. AttributeSet (속성 세트)

게임플레이 속성의 현재 값을 저장하고 관리합니다.

#### CharacterAttributeSet
```cpp
- Health (현재 체력)
- MaxHealth (최대 체력)
- Stamina (현재 스태미나)
- MaxStamina (최대 스태미나)
- MoveSpeed (이동 속도)
```

#### CombatAttributeSet
```cpp
- AttackPower (공격력)
- Defense (방어력)
- CriticalChance (크리티컬 확률, 0-100)
- CriticalDamage (크리티컬 데미지 배율)
- Damage (메타 속성 - 임시 데미지 전달용)
```

#### AmmoAttributeSet
```cpp
- CurrentAmmo (현재 탄약)
- MaxAmmo (최대 탄약)
- ReserveAmmo (예비 탄약)
```

**주요 함수:**
- `PreAttributeChange`: 속성 변경 전 값 클램핑
- `PostGameplayEffectExecute`: GameplayEffect 실행 후 최종 처리
- `OnRep_*`: 네트워크 복제 시 호출되는 콜백

### 2. GameplayEffect (게임플레이 효과)

속성을 수정하는 효과입니다.

**Duration 타입:**
- **Instant**: 즉시 실행 (예: 데미지, 힐)
- **Duration**: 일정 시간 지속 (예: 5초간 버프)
- **Infinite**: 무한 지속, 수동 제거 필요 (예: 패시브)

**GASGameplayEffectTypes 헬퍼 함수:**
```cpp
CreateInstantDamageEffect()        // 즉시 데미지
CreateInstantHealEffect()          // 즉시 힐
CreateHealthRegenerationEffect()   // 체력 재생
CreateStaminaCostEffect()          // 스태미나 소모
CreateStaminaRegenerationEffect()  // 스태미나 재생
CreateMoveSpeedModifierEffect()    // 이동 속도 변경
CreateAmmoConsumptionEffect()      // 탄약 소모
CreateReloadEffect()               // 재장전
```

### 3. GameplayAbility (게임플레이 어빌리티)

캐릭터가 수행할 수 있는 행동(스킬, 공격, 이동)을 정의합니다.

#### 어빌리티 생명주기
```
1. CanActivateAbility() - 활성화 가능 여부 체크
2. ActivateAbility()    - 어빌리티 시작
3. CommitAbility()      - 코스트 지불 및 쿨다운 시작
4. EndAbility()         - 어빌리티 종료
```

#### 구현된 어빌리티

**GA_Sprint (달리기)**
```cpp
- 스태미나 소모하며 이동 속도 1.5배 증가
- 스태미나가 0이 되면 자동 취소
- Shift 키 유지 중 지속
```

**GA_Jump (점프)**
```cpp
- 스태미나 20 소모
- Character->Jump() 호출
- 공중에서는 점프 불가
```

**GA_Shoot (사격)**
```cpp
- 탄약 1개 소모
- 라인 트레이스로 타겟 감지
- 크리티컬 확률에 따라 데미지 증가
- 탄 퍼짐 적용 (SpreadAngle)
```

**GA_Reload (재장전)**
```cpp
- ReserveAmmo에서 CurrentAmmo로 탄약 이동
- 재장전 애니메이션 재생
- 재장전 중 다른 행동 불가
```

**GA_Aim (조준)**
```cpp
- 카메라 FOV 감소 (줌인)
- 이동 속도 0.5배 감소
- 우클릭 유지 중 지속
```

### 4. AbilitySystemComponent (ASC)

GAS의 핵심 컴포넌트로, 모든 어빌리티와 속성을 관리합니다.

**ShooterAbilitySystemComponent 주요 함수:**
```cpp
GiveAbility()                  // 어빌리티 부여
GiveAbilities()                // 여러 어빌리티 한번에 부여
RemoveAbility()                // 어빌리티 제거
TryActivateAbilityByClass()    // 클래스로 어빌리티 활성화
ApplyGameplayEffectToSelf()    // 자신에게 효과 적용
ApplyGameplayEffectToTarget()  // 타겟에게 효과 적용
GetAttributeValue()            // 속성 값 조회
```

**속성 변경 델리게이트:**
```cpp
HealthChangedDelegate   // Health 변경 시 호출
StaminaChangedDelegate  // Stamina 변경 시 호출
AmmoChangedDelegate     // CurrentAmmo 변경 시 호출
```

## 🎮 캐릭터 클래스

### ShooterCharacterBase

모든 캐릭터의 베이스 클래스로 `IAbilitySystemInterface`를 구현합니다.

**주요 기능:**
- AbilitySystemComponent 소유
- 모든 AttributeSet 초기화
- 기본 어빌리티 부여
- 속성 변경 콜백 처리
- 사망 처리

**블루프린트 설정:**
```cpp
DefaultAbilities    // 시작 시 부여되는 어빌리티 목록
StartupEffects      // 시작 시 적용되는 GameplayEffect 목록
```

### ShooterPlayerCharacter

플레이어가 조종하는 캐릭터입니다.

**컴포넌트:**
- SpringArmComponent: 카메라 암
- CameraComponent: 플레이어 시점 카메라

**Enhanced Input System 바인딩:**
```cpp
MoveAction      -> WASD 이동
LookAction      -> 마우스 시점 회전
JumpAction      -> Space 점프
SprintAction    -> Shift 달리기
ShootAction     -> 마우스 좌클릭 사격
AimAction       -> 마우스 우클릭 조준
ReloadAction    -> R 재장전
```

## 🏷️ GameplayTags

`Config/DefaultGameplayTags.ini`에 정의되어 있습니다.

**태그 카테고리:**
```
Ability.*          // 어빌리티 식별
State.*            // 캐릭터 상태 (Dead, Reloading, Aiming, Sprinting)
Effect.*           // 효과 타입 (Damage, Heal, Stamina)
Event.*            // 이벤트 (Montage.Reload.Complete)
Weapon.Type.*      // 무기 타입 (Rifle, Pistol, Shotgun, Sniper)
Damage.Type.*      // 데미지 타입 (Bullet, Explosion, Melee)
Input.*            // 입력 태그
```

## 🎨 UI 시스템

### ShooterHUDWidget

메인 HUD 위젯으로 GAS 속성 변경에 자동으로 반응합니다.

**블루프린트 구현 함수:**
```cpp
UpdateHealthBar(HealthPercent, CurrentHealth, MaxHealth)
UpdateStaminaBar(StaminaPercent, CurrentStamina, MaxStamina)
UpdateAmmoCounter(CurrentAmmo, MaxAmmo, ReserveAmmo)
ShowLowAmmoWarning(bShow)
ShowReloadPrompt(bShow)
```

**사용 방법:**
1. UShooterHUDWidget을 상속하는 블루프린트 생성
2. 위 함수들을 블루프린트에서 구현 (UI 요소 업데이트)
3. `InitializeWithCharacter()`로 캐릭터와 연결

## 🚀 시작하기

### 1. 블루프린트 설정

**BP_ShooterPlayer (ShooterPlayerCharacter 상속):**
```
DefaultAbilities:
  - GA_Sprint
  - GA_Jump
  - GA_Shoot
  - GA_Reload
  - GA_Aim

StartupEffects:
  - GE_StaminaRegeneration (스태미나 자동 재생)
```

**Enhanced Input 설정:**
1. Input Mapping Context 생성
2. Input Action 생성 (Move, Look, Jump, Sprint, Shoot, Aim, Reload)
3. BP_ShooterPlayer에 할당

### 2. GameplayEffect 블루프린트 생성

C++ 헬퍼 함수를 사용하거나, 블루프린트로 직접 생성:

**GE_StaminaRegeneration (예시):**
```
Duration Policy: Infinite
Period: 1.0
Modifiers:
  - Attribute: CharacterAttributeSet.Stamina
  - Operation: Add
  - Magnitude: 10.0 (초당 10씩 재생)
```

### 3. HUD 위젯 생성

1. WBP_ShooterHUD (UShooterHUDWidget 상속) 생성
2. 블루프린트에서 UI 요소 배치 (ProgressBar, TextBlock 등)
3. `UpdateHealthBar` 등의 함수 구현
4. PlayerController의 BeginPlay에서 위젯 생성 및 표시

## 📚 학습 포인트

### 네트워크 리플리케이션
```cpp
// AttributeSet
GetLifetimeReplicatedProps()      // 복제할 속성 등록
DOREPLIFETIME_CONDITION_NOTIFY()  // 조건부 복제

// AbilitySystemComponent
SetIsReplicated(true)
SetReplicationMode(Mixed)

// Character
HasAuthority()  // 서버인지 확인
IsLocallyControlled()  // 로컬 제어인지 확인
```

### 속성 수정 방식
```cpp
// ❌ 직접 수정 (권장하지 않음)
CharacterAttributeSet->SetHealth(100.f);

// ✅ GameplayEffect 사용 (권장)
FGameplayEffectSpecHandle HealSpec = CreateInstantHealEffect(ASC, 50.f);
ASC->ApplyGameplayEffectSpecToSelf(*HealSpec.Data.Get());
```

### 어빌리티 활성화 조건
```cpp
bool UGA_Sprint::CanActivateAbility()
{
    // 1. 부모 클래스 체크 (쿨다운, 코스트, 태그)
    if (!Super::CanActivateAbility(...)) return false;

    // 2. 커스텀 조건 (스태미나 충분한지)
    if (Stamina < MinStamina) return false;

    return true;
}
```

### 메타 속성 (Meta Attribute)
```cpp
// Damage는 메타 속성 - 실제 저장되지 않음
// PostGameplayEffectExecute에서 Health를 감소시키는 데 사용
if (Data.EvaluatedData.Attribute == GetDamageAttribute())
{
    float LocalDamage = GetDamage();
    SetDamage(0.f);  // 메타 속성 초기화

    // 실제 Health 감소
    ASC->ApplyModToAttribute(HealthAttribute, EGameplayModOp::Additive, -LocalDamage);
}
```

## 🔧 확장 아이디어

1. **무기 시스템**: 여러 무기 타입, 무기 전환
2. **인벤토리**: 아이템 획득, 탄약 보급
3. **AI 적**: GAS를 사용하는 AI 캐릭터
4. **멀티플레이어**: 네트워크 동기화 테스트
5. **스킬 트리**: 레벨업 시 어빌리티 해금
6. **상태 이상**: 독, 기절, 슬로우 등
7. **GameplayCue**: 타격 이펙트, 사운드 추가

## 📖 참고 자료

- [Unreal Engine GAS Documentation](https://docs.unrealengine.com/5.3/en-US/gameplay-ability-system-for-unreal-engine/)
- [GASDocumentation (Community)](https://github.com/tranek/GASDocumentation)
- [Action RPG Sample](https://www.unrealengine.com/marketplace/en-US/product/action-rpg)

---

**프로젝트 생성일**: 2026-02-18
**Unreal Engine 버전**: 5.3+
**제작**: Claude with GAS
