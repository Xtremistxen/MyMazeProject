
#include "MazeSaveGame.h"

UMazeSaveGame::UMazeSaveGame()
{
    // Everyone starts with Level 1 unlocked.
    // The other levels unlock as the player completes each maze.
    HighestUnlockedLevel = 1;
}
