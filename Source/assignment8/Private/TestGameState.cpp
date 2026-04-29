#include "TestGameState.h"
#include "PointItem.h"
#include "SpawnItem.h"
#include "MyGameInstance.h" 
#include "Kismet/GameplayStatics.h"

ATestGameState::ATestGameState()
{
    Score = 0;
    SpawnedCoinCount = 0;
    CollectedCoinCount = 0;
    LevelDuration = 30.0f;
    CurrentLevelIndex = 0;
    MaxLevels = 3;
}

void ATestGameState::BeginPlay()
{
    Super::BeginPlay();

    // 1. 현재 맵 이름을 가져와서 리스트의 몇 번째인지 스스로 찾기 (인덱스 동기화)
    FString MapName = GetWorld()->GetMapName();
    MapName.RemoveFromStart(GetWorld()->StreamingLevelsPrefix);

    for (int32 i = 0; i < LevelMapNames.Num(); i++)
    {
        if (LevelMapNames[i].ToString() == MapName)
        {
            CurrentLevelIndex = i;
            break;
        }
    }

    // 2. 찾은 인덱스를 GameInstance에도 업데이트 (백업)
    UMyGameInstance* GI = Cast<UMyGameInstance>(GetGameInstance());
    if (GI)
    {
        GI->CurrentLevelIndex = CurrentLevelIndex;
    }

    UE_LOG(LogTemp, Warning, TEXT("!!! Started Level: %s (Index: %d)"), *MapName, CurrentLevelIndex);

    StartLevel(); 
}

int32 ATestGameState::GetScore() const { return Score; }

void ATestGameState::AddScore(int32 Amount)
{
    Score += Amount;
    UE_LOG(LogTemp, Warning, TEXT("Score: %d"), Score);
}

void ATestGameState::StartLevel()
{
    SpawnedCoinCount = 0;
    CollectedCoinCount = 0;
    
    // 현재 인덱스에 맞는 시간 설정
    if (LevelDurations.IsValidIndex(CurrentLevelIndex))
    {
       LevelDuration = LevelDurations[CurrentLevelIndex];
    }
    else
    {
       LevelDuration = 30.0f; 
    }
    
    TArray<AActor*> FoundVolumes;
    UGameplayStatics::GetAllActorsOfClass(GetWorld(), ASpawnItem::StaticClass(), FoundVolumes);
    
    const int32 ItemToSpawn = 40;
       
    for (int32 i = 0; i < ItemToSpawn; i++)
    {
       if (FoundVolumes.Num() > 0)
       {
          ASpawnItem* SpawnVolume = Cast<ASpawnItem>(FoundVolumes[0]);
          if (SpawnVolume)
          {
             AActor* SpawnedActor = SpawnVolume->SpawnRandomItem();
             if (SpawnedActor && SpawnedActor->IsA(APointItem::StaticClass()))
             {
                SpawnedCoinCount++;
             }
          }           
       }
    }
    
    GetWorldTimerManager().SetTimer(LevelTimerHandle, this, &ATestGameState::OnLevelTimeUp, LevelDuration, false);
}

void ATestGameState::OnLevelTimeUp() { EndLevel(); }

void ATestGameState::OnCoinCollected()
{
    CollectedCoinCount++;
    
    if (SpawnedCoinCount > 0 && CollectedCoinCount >= SpawnedCoinCount)
    {
        EndLevel();
    }
}

void ATestGameState::EndLevel()
{
    GetWorldTimerManager().ClearTimer(LevelTimerHandle);
    
    // 다음 맵 인덱스 계산
    int32 NextLevelIndex = CurrentLevelIndex + 1;

    UE_LOG(LogTemp, Warning, TEXT("!!! EndLevel Called. Next Index should be: %d"), NextLevelIndex);

    // 마지막 스테이지 체크
    if (NextLevelIndex >= MaxLevels)
    {
        OnGameOver();
        UMyGameInstance* GI = Cast<UMyGameInstance>(GetGameInstance());
        if (GI) GI->CurrentLevelIndex = 0;
        return;
    }
       
    // 다음 맵 열기
    if (LevelMapNames.IsValidIndex(NextLevelIndex))
    {
        FName NextMapName = LevelMapNames[NextLevelIndex];
        UE_LOG(LogTemp, Warning, TEXT("!!! Opening Next Map: %s"), *NextMapName.ToString());
        
        // GameInstance에 다음 번호를 미리 저장
        UMyGameInstance* GI = Cast<UMyGameInstance>(GetGameInstance());
        if (GI) GI->CurrentLevelIndex = NextLevelIndex;

        UGameplayStatics::OpenLevel(GetWorld(), NextMapName);
    }
    else
    {
        OnGameOver();
    }
}

void ATestGameState::OnGameOver()
{
    UE_LOG(LogTemp, Warning, TEXT("Game Over!!"));
}