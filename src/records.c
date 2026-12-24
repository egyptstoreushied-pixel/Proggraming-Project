#include <stdio.h>
#include "ui.h"
#include "tools.h"
#include "profile.h"
#include "save.h"
#include <windows.h>
#include "engine.h"
#include <stdlib.h>
#include <time.h>

int ranksHigher(PROFILE a, PROFILE b)
{
    if (a.highest != b.highest)
    {
        return a.highest > b.highest;
    }
    return a.wins > b.wins;
}

void topPlayersLeaderBoard()
{
    PROFILE profiles[MAX_PROFILES];
    int numberofProfiles = loadAllProfiles(profiles, MAX_PROFILES);
    for (int i = 0; i < numberofProfiles - 1; i++)
    {
        int best = i;

        for (int j = i + 1; j < numberofProfiles; j++)
        {
            if (ranksHigher(profiles[j], profiles[best]))
                best = j;
        }

        if (best != i)
        {
            PROFILE temp = profiles[i];
            profiles[i] = profiles[best];
            profiles[best] = temp;
        }
    }
    clearScreen();
    msg("                TOP PLAYERS LEADERBOARD                \n", WHITE, BOLD, BG_BLUE);

    if (numberofProfiles == 0)
    {
        msg("No players yet.\n", RED, BOLD, NONE);
        return;
    }

    msgf(YELLOW, BOLD, NONE, "%-5s| %-32s| %-8s| %-10s| %s\n",
         "Rank", "Player Name", "Highest", "W-L-D", "Matches");

    for (int i = 0; i < numberofProfiles; i++)
    {
        char name[MAX_FULL_NAME_LEN];
        sprintf(name, "%s %s %s", profiles[i].first, profiles[i].middle, profiles[i].last);

        char wld[20];
        sprintf(wld, "%d-%d-%d", profiles[i].wins, profiles[i].losses, profiles[i].draws);

        msgf(WHITE, NONE, NONE, "%-5d| %-32s| %-8d| %-10s| %d\n",
             i + 1, name, profiles[i].highest, wld, profiles[i].matches);
    }
    msg("Press Enter to go back...", BLUE, BOLD, NONE);
    getchar();
}
