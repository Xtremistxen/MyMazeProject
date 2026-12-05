
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MazeExit.generated.h"

class UBoxComponent;
class UStaticMeshComponent;
class UUserWidget;

UCLASS()
class MYMAZEPROJECT_API AMazeExit : public AActor
{
    GENERATED_BODY()

public:

    AMazeExit();

protected:

    virtual void BeginPlay() override;

    // Detects when the player reaches the exit.
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Exit")
    UBoxComponent* ExitCollision;

    // Lets us add a doorway, portal, or other exit mesh.
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Exit")
    UStaticMeshComponent* ExitMesh;

    // Set this depending on which maze the exit is placed in.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Progression",
        meta = (ClampMin = "1", ClampMax = "3"))
    int32 CurrentLevel = 1;

    // Stops the exit from triggering more than once.
    UPROPERTY(BlueprintReadOnly, Category = "Progression")
    bool bLevelCompleted = false;

    // We'll assign our victory screen to this later.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
    TSubclassOf<UUserWidget> VictoryWidgetClass;

    // Runs when something enters the exit collision box.
    UFUNCTION()
    void OnExitOverlap(
        UPrimitiveComponent* OverlappedComponent,
        AActor* OtherActor,
        UPrimitiveComponent* OtherComp,
        int32 OtherBodyIndex,
        bool bFromSweep,
        const FHitResult& SweepResult);

    // Handles everything that happens when the player wins.
    void CompleteLevel();
};
