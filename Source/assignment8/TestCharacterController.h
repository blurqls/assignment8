#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "TestCharacterController.generated.h"

class UInputMappingContext;
class UInputAction;
class UUserWidget;
class UTextBlock;

UCLASS()
class ASSIGNMENT8_API ATestCharacterController : public APlayerController
{
	GENERATED_BODY()
    
public:
	ATestCharacterController();
    
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
    
	// --- Input Actions ---
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	TObjectPtr<UInputAction> InputMove;
    
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	TObjectPtr<UInputAction> InputLook;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "InputContext")
	TObjectPtr<UInputMappingContext> InputMappingContext;
    
	// --- UI ---
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
	TSubclassOf<UUserWidget> HUDWidgetClass;
    
protected:  
	UPROPERTY()
	UUserWidget* CurrentHUD;
	
	UPROPERTY()
	UTextBlock* CachedProgressText;   // 수집 현황 (현재 / 전체)
    
	UPROPERTY()
	UTextBlock* CachedRemainingText;  // 남은 갯수 (Left: N)

	UPROPERTY()
	UTextBlock* CachedLevelNameText;  // 레벨 이름

	UPROPERTY()
	UTextBlock* CachedTimeText;       // 시간

	UPROPERTY()
	UTextBlock* CachedHPText;         // 캐릭터 HP
	
protected:
	// 입력을 처리하기 위한 가상 함수 오버라이드
	virtual void SetupInputComponent() override;
	

public:
	// 다음 스테이지 버튼용 (GameState의 EndLevel 호출)
	UFUNCTION(BlueprintCallable, Category = "GameControl")
	void OnNextStagePressed();

	// 나가기 버튼용 (게임 종료)
	UFUNCTION(BlueprintCallable, Category = "GameControl")
	void OnQuitPressed();
};