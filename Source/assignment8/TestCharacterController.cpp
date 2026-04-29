#include "TestCharacterController.h"
#include "Blueprint/UserWidget.h" 
#include "EnhancedInputSubsystems.h"
#include "Components/TextBlock.h"
#include "TestGameState.h"
#include "TestCharacter.h" 
#include "Kismet/KismetSystemLibrary.h"
#include "Kismet/GameplayStatics.h"

ATestCharacterController::ATestCharacterController()
    : InputMappingContext(nullptr), InputLook(nullptr), InputMove(nullptr), CurrentHUD(nullptr)
{
    PrimaryActorTick.bCanEverTick = true;
}

void ATestCharacterController::BeginPlay()
{
    Super::BeginPlay();
    
    if (ULocalPlayer* LocalPlayer = GetLocalPlayer())
    {
       if (UEnhancedInputLocalPlayerSubsystem* SubSystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
       {
          if (InputMappingContext)
          {
             SubSystem->AddMappingContext(InputMappingContext, 0);
          }
       }
    }
    
    if (HUDWidgetClass)
    {
       CurrentHUD = CreateWidget<UUserWidget>(this, HUDWidgetClass);
       if (CurrentHUD)
       {
          CurrentHUD->AddToViewport();

          // 위젯 이름 바인딩 (에디터의 Is Variable 이름과 일치해야 함)
          CachedProgressText = Cast<UTextBlock>(CurrentHUD->GetWidgetFromName(TEXT("ProgressText")));
          CachedRemainingText = Cast<UTextBlock>(CurrentHUD->GetWidgetFromName(TEXT("RemainingText")));
          CachedLevelNameText = Cast<UTextBlock>(CurrentHUD->GetWidgetFromName(TEXT("LevelNameText")));
          CachedTimeText = Cast<UTextBlock>(CurrentHUD->GetWidgetFromName(TEXT("TimeText")));
          CachedHPText = Cast<UTextBlock>(CurrentHUD->GetWidgetFromName(TEXT("HPText")));
       }
    }
}

void ATestCharacterController::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (!CurrentHUD) return;

    ATestGameState* GS = Cast<ATestGameState>(UGameplayStatics::GetGameState(GetWorld()));
    if (GS)
    {
        // 1. 수집 현황 (예: 5 / 40)
        if (CachedProgressText)
        {
            CachedProgressText->SetText(FText::Format(
                FText::FromString(TEXT("{0} / {1}")),
                FText::AsNumber(GS->CollectedCoinCount),
                FText::AsNumber(GS->SpawnedCoinCount)
            ));
        }

        // 2. 남은 갯수 
        if (CachedRemainingText)
        {
            int32 LeftCount = GS->SpawnedCoinCount - GS->CollectedCoinCount;
            CachedRemainingText->SetText(FText::Format(
                FText::FromString(TEXT("Left: {0}")),
                FText::AsNumber(FMath::Max(0, LeftCount))
            ));
        }

        // 3. 현재 레벨 이름
        if (CachedLevelNameText)
        {
        	
        	FString MapName = GetWorld()->GetMapName();

        
        	MapName.RemoveFromStart(GetWorld()->StreamingLevelsPrefix);

        
        	CachedLevelNameText->SetText(FText::FromString(MapName));
        }

        // 4. 남은 시간
        if (CachedTimeText)
        {
            float Remain = GS->GetWorldTimerManager().GetTimerRemaining(GS->LevelTimerHandle);
            CachedTimeText->SetText(FText::AsNumber(FMath::Max(0.0f, Remain)));
        }
    }

   
    if (CachedHPText)
    {
        if (ATestCharacter* TestChar = Cast<ATestCharacter>(GetPawn()))
        {
            int32 HPValue = FMath::RoundToInt(TestChar->Health);
            CachedHPText->SetText(FText::Format(
                FText::FromString(TEXT("HP: {0}")),
                FText::AsNumber(HPValue)
            ));
        }
        else
        {
            CachedHPText->SetText(FText::FromString(TEXT("HP: 0")));
        }
    }
}


void ATestCharacterController::SetupInputComponent()
{
	Super::SetupInputComponent();

	
	InputComponent->BindKey(EKeys::Q, IE_Pressed, this, &ATestCharacterController::OnQuitPressed);

	
	InputComponent->BindKey(EKeys::E, IE_Pressed, this, &ATestCharacterController::OnNextStagePressed);
}

void ATestCharacterController::OnNextStagePressed()
{
	ATestGameState* GS = Cast<ATestGameState>(UGameplayStatics::GetGameState(GetWorld()));
	if (GS)
	{
		GS->EndLevel();
	}
}

void ATestCharacterController::OnQuitPressed()
{
	
	UKismetSystemLibrary::QuitGame(GetWorld(), this, EQuitPreference::Quit, false);
}