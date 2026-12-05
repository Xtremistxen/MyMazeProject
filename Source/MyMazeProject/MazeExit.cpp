
#include "MazeExit.h"
#include "MazeCharacter.h"
#include "MazeGameInstance.h"

#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Blueprint/UserWidget.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"

AMazeExit::AMazeExit()
{
    // No need to run Tick every frame for an exit.
    PrimaryActorTick.bCanEverTick = false;

    // Create the collision box that detects the player.
    ExitCollision = CreateDefaultSubobject<UBoxComponent>(
        TEXT("ExitCollision"));

    RootComponent = ExitCollision;

    ExitCollision->SetBoxExtent(FVector(100.0f, 100.0f, 100.0f));
    ExitCollision->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    ExitCollision->SetCollisionResponseToAllChannels(ECR_Ignore);
    ExitCollision->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
    ExitCollision->SetGenerateOverlapEvents(true);

    // Optional mesh so the player can actually see the exit.
    ExitMesh = CreateDefaultSubobject<UStaticMeshComponent>(
        TEXT("ExitMesh"));

    ExitMesh->SetupAttachment(RootComponent);
    ExitMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void AMazeExit::BeginPlay()
{
    Super::BeginPlay();

    // Listen for anything entering our exit box.
    ExitCollision->OnComponentBeginOverlap.AddDynamic(
        this, &AMazeExit::OnExitOverlap);
}

void AMazeExit::OnExitOverlap(
    UPrimitiveComponent* OverlappedComponent,
    AActor* OtherActor,
    UPrimitiveComponent* OtherComp,
    int32 OtherBodyIndex,
    bool bFromSweep,
    const FHitResult& SweepResult)
{
    // Don't complete the same level twice.
    if (bLevelCompleted)
    {
        return;
    }

    // Make sure it's actually our player entering the exit.
    AMazeCharacter* Player = Cast<AMazeCharacter>(OtherActor);

    if (Player && Player->IsPlayerControlled())
    {
        CompleteLevel();
    }
}

void AMazeExit::CompleteLevel()
{
    bLevelCompleted = true;

    // Turn off the collision now that the player has won.
    ExitCollision->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    UE_LOG(LogTemp, Warning,
        TEXT("Level %d completed!"), CurrentLevel);

    // Grab our game instance so we can unlock the next maze.
    UMazeGameInstance* MazeGI =
        Cast<UMazeGameInstance>(GetGameInstance());

    if (MazeGI && CurrentLevel < 3)
    {
        // UnlockLevel also saves the player's progress.
        MazeGI->UnlockLevel(CurrentLevel + 1);
    }

    if (CurrentLevel == 3)
    {
        UE_LOG(LogTemp, Warning,
            TEXT("Congratulations! All mazes completed!"));
    }

    APlayerController* PC =
        UGameplayStatics::GetPlayerController(this, 0);

    // Show the victory screen once we have one assigned.
    if (PC && VictoryWidgetClass)
    {
        UUserWidget* VictoryWidget =
            CreateWidget<UUserWidget>(PC, VictoryWidgetClass);

        if (VictoryWidget)
        {
            VictoryWidget->AddToViewport();

            // Let the player interact with the victory menu.
            PC->SetShowMouseCursor(true);

            FInputModeUIOnly InputMode;
            InputMode.SetWidgetToFocus(VictoryWidget->TakeWidget());
            PC->SetInputMode(InputMode);

            // Pause everything while the victory screen is open.
            UGameplayStatics::SetGamePaused(this, true);
        }
    }
}

