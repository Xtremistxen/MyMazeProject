
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "MazeSaveGame.generated.h"

UCLASS()
class MYMAZEPROJECT_API UMazeSaveGame : public USaveGame
{
    GENERATED_BODY()

public:

    UMazeSaveGame();

    // Keeps track of the highest level the player has unlocked.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, SaveGame, Category = "Progression")
    int32 HighestUnlockedLevel;
};

