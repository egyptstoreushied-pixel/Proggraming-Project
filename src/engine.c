#include <stdio.h>
#include "ui.h"
#include "tools.h"
#include "profile.h"
#include "save.h"
#include <windows.h>
#include "engine.h"
#include <stdlib.h>

void playPVP(GAME *game, PROFILE *p1, PROFILE *p2)
{
    game->Id = generateGameId();
    game->Mode = 1;
    
}