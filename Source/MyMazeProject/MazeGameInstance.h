
#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "MazeGameInstance.generated.h"

class UMazeSaveGame;

UCLASS()
class MYMAZEPROJECT_API UMazeGameInstance : public UGameInstance
{
    GENERATED_BODY()

public:

    // Runs when the game instance first starts up.
    virtual void Init() override;

    // Loads the player's saved progress.
    UFUNCTION(BlueprintCallable, Category = "Progression")
    void LoadProgress();

    // Saves the player's current progress.
    UFUNCTION(BlueprintCallable, Category = "Progression")
    void SaveProgress();

    // Unlocks a level after completing the previous maze.
    UFUNCTION(BlueprintCallable, Category = "Progression")
    void UnlockLevel(int32 LevelNumber);

    // Checks if the player is allowed to enter a level.
    UFUNCTION(BlueprintPure, Category = "Progression")
    bool IsLevelUnlocked(int32 LevelNumber) const;

    // Returns the highest level the player has unlocked.
    UFUNCTION(BlueprintPure, Category = "Progression")
    int32 GetHighestUnlockedLevel() const;

    // Stores the player's volume settings between levels
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio Settings")
    float MasterVolume = 1.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio Settings")
    float MusicVolume = 1.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio Settings")
    float SFXVolume = 1.0f;

protected:

    // Everyone starts with Level 1 unlocked.
    UPROPERTY(BlueprintReadOnly, Category = "Progression")
    int32 HighestUnlockedLevel = 1;

private:

    // Holds our save game object.
    UPROPERTY()
    UMazeSaveGame* SaveData = nullptr;

    // Name and index used for our save file.
    FString SaveSlotName = TEXT("MazeProgress");
    int32 UserIndex = 0;
};

