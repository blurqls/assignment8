#include "TestCharacter.h"
#include "EnhancedInputComponent.h"
#include "TestCharacterController.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "InputActionValue.h" 

ATestCharacter::ATestCharacter()
{
    PrimaryActorTick.bCanEverTick = true;
    
    // Camera Components
    SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
    SpringArm->SetupAttachment(RootComponent);
    SpringArm->TargetArmLength = 100.f;
    SpringArm->bUsePawnControlRotation = true;
    
    CameraComp = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
    CameraComp->SetupAttachment(SpringArm); 
    CameraComp->bUsePawnControlRotation = false;
	
	MaxHealth = 100.f;
	Health = MaxHealth;
}

void ATestCharacter::BeginPlay()
{
    Super::BeginPlay();
}

void ATestCharacter::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
}

void ATestCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
    
    if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
    {
        
        if (ATestCharacterController* PlayerController = Cast<ATestCharacterController>(GetController()))
        {
         
            if (PlayerController->InputMove)
            {
                EnhancedInputComponent->BindAction(
                    PlayerController->InputMove,
                    ETriggerEvent::Triggered,
                    this,
                    &ATestCharacter::Move);
            }
          
          
            if (PlayerController->InputLook)
            {
                EnhancedInputComponent->BindAction(
                    PlayerController->InputLook,
                    ETriggerEvent::Triggered,
                    this,
                    &ATestCharacter::Look);
            }
        }
    }
}

void ATestCharacter::Move(const FInputActionValue& value)
{
    if (!Controller) return;
    
    const FVector2D MoveInput = value.Get<FVector2D>();
    

    if (!FMath::IsNearlyZero(MoveInput.X))
    {
       AddMovementInput(GetActorForwardVector(), MoveInput.X);
    }


    if (!FMath::IsNearlyZero(MoveInput.Y))
    {
       AddMovementInput(GetActorRightVector(), MoveInput.Y);
    }
}

void ATestCharacter::Look(const FInputActionValue& value)
{
    FVector2D LookInput = value.Get<FVector2D>();
    
    AddControllerYawInput(LookInput.X);
    AddControllerPitchInput(LookInput.Y);
}

// 체력 회복 함수
void ATestCharacter::AddHealth(float Amount)
{
	// 체력을 회복시킴. 최대 체력을 초과하지 않도록 제한함
	Health = FMath::Clamp(Health + Amount, 0.0f, MaxHealth);
	UE_LOG(LogTemp, Log, TEXT("Health increased to: %f"), Health);
}

// 데미지 처리 함수
float ATestCharacter::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	// 기본 데미지 처리 로직 호출 (필수는 아님)
	float ActualDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);

	// 체력을 데미지만큼 감소시키고, 0 이하로 떨어지지 않도록 Clamp
	Health = FMath::Clamp(Health - DamageAmount, 0.0f, MaxHealth);
	UE_LOG(LogTemp, Warning, TEXT("Health decreased to: %f"), Health);

	// 체력이 0 이하가 되면 사망 처리
	if (Health <= 0.0f)
	{
		OnDeath();
	}

	// 실제 적용된 데미지를 반환
	return ActualDamage;
}

// 사망 처리 함수
void ATestCharacter::OnDeath()
{
	UE_LOG(LogTemp, Error, TEXT("Character is Dead!"));

	// 사망 후 로직
}