
#include "MazeGameInstance.h"
#include "MazeSaveGame.h"
#include "Kismet/GameplayStatics.h"

void UMazeGameInstance::Init()
{
    Super::Init();

    // Load our progress as soon as the game starts.
    LoadProgress();
}

void UMazeGameInstance::LoadProgress()
{
    // Check if the player already has a save file.
    if (UGameplayStatics::DoesSaveGameExist(SaveSlotName, UserIndex))
    {
        SaveData = Cast<UMazeSaveGame>(
            UGameplayStatics::LoadGameFromSlot(
                SaveSlotName, UserIndex));
    }

    // If there isn't a valid save, make a fresh one.
    if (!SaveData)
    {
        SaveData = Cast<UMazeSaveGame>(
            UGameplayStatics::CreateSaveGameObject(
                UMazeSaveGame::StaticClass()));

        HighestUnlockedLevel = 1;
        SaveProgress();
    }
    else
    {
        // Restore progress and keep it within our three levels.
        HighestUnlockedLevel = FMath::Clamp(
            SaveData->HighestUnlockedLevel, 1, 3);
    }

    UE_LOG(LogTemp, Warning,
        TEXT("Progress loaded! Highest unlocked level: %d"),
        HighestUnlockedLevel);
}

void UMazeGameInstance::SaveProgress()
{
    // Make sure we actually have a save object.
    if (!SaveData)
    {
        SaveData = Cast<UMazeSaveGame>(
            UGameplayStatics::CreateSaveGameObject(
                UMazeSaveGame::StaticClass()));
    }

    if (!SaveData)
    {
        UE_LOG(LogTemp, Error, TEXT("Could not create save data!"));
        return;
    }

    // Copy our current progress into the save file.
    SaveData->HighestUnlockedLevel = HighestUnlockedLevel;

    if (UGameplayStatics::SaveGameToSlot(
        SaveData, SaveSlotName, UserIndex))
    {
        UE_LOG(LogTemp, Warning,
            TEXT("Progress saved! Highest unlocked level: %d"),
            HighestUnlockedLevel);
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("Failed to save progress!"));
    }
}

void UMazeGameInstance::UnlockLevel(int32 LevelNumber)
{
    // We only have three levels in our game.
    if (LevelNumber < 1 || LevelNumber > 3)
    {
        return;
    }

    // Don't overwrite progress with a lower level.
    if (LevelNumber > HighestUnlockedLevel)
    {
        HighestUnlockedLevel = LevelNumber;

        UE_LOG(LogTemp, Warning,
            TEXT("Level %d unlocked!"), LevelNumber);

        // Save right away so the player doesn't lose progress.
        SaveProgress();
    }
}

bool UMazeGameInstance::IsLevelUnlocked(int32 LevelNumber) const
{
    // Only allow valid levels that the player has unlocked.
    return LevelNumber >= 1 &&
        LevelNumber <= 3 &&
        LevelNumber <= HighestUnlockedLevel;
}

int32 UMazeGameInstance::GetHighestUnlockedLevel() const
{
    // Give our UI access to the player's current progress.
    return HighestUnlockedLevel;
}
