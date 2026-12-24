#include <stdio.h>
#include "ui.h"
#include "tools.h"
#include "profile.h"
#include "save.h"
#include <windows.h>
#include "engine.h"
#include <stdlib.h>
#include "records.h"
#include <time.h>
#include <string.h>

PROFILE profile;
GAME game;

void mainmenu();

void leadboard()
{
    clearScreen();
    msg("Choose Option: \n", RED, BOLD, BG_WHITE);
    msg("[1] Top Players Leaderboard\n", BLUE, BOLD, NONE);
    msg("[2] Search by Player Name\n", BLUE, BOLD, NONE);
    msg("[3] Highest Score Record\n", BLUE, BOLD, NONE);
    msg("[4] Recent Matches\n", BLUE, BOLD, NONE);
    msg("[5] Date Searchh\n", BLUE, BOLD, NONE);
    msg("[6] Back to Main Menu\n", BLUE, BOLD, NONE);
    int chooice = readInt(1, 6);
    if (chooice == 1)
    {
        topPlayersLeaderBoard();
        leadboard();
    }
    else if (chooice == 2)
    {
        playerSearch();
        leadboard();
    }
    else if (chooice == 3)
    {
        highestScore();
        leadboard();
    }
    else if (chooice == 4)
    {
        recentMatches();
        leadboard();
    }
    else if (chooice == 5)
    {
        dateSearch();
        leadboard();
    }
    else if (chooice == 6)
    {
        mainmenu();
    }
}

void mainmenu()
{
    clearScreen();
    msg("Choose Option: \n", RED, BOLD, BG_WHITE);
    msg("[1] PVP\n", BLUE, BOLD, NONE);
    msg("[2] PVC\n", BLUE, BOLD, NONE);
    msg("[3] LOAD GAME\n", BLUE, BOLD, NONE);
    msg("[4] LEADBOARD & MATCHES HISTORY & Match History Queries\n", BLUE, BOLD, NONE);
    msg("[5] HOW TO PLAY/RULES\n", BLUE, BOLD, NONE);
    msg("[6] EXIT GAME\n", BLUE, BOLD, NONE);
    int chooice = readInt(1, 6);
    if (chooice == 1)
    {
        clearScreen();
        msg("Choose Option For Second Player:  \n", RED, BOLD, BG_WHITE);
        msg("[1] Create New Profile\n", BLUE, BOLD, NONE);
        msg("[2] Load Profile\n", BLUE, BOLD, NONE);
        if (readInt(1, 2) == 1)

        {
            PROFILE pvpProfile = createProfile();
            playPVP(&game, &profile, &pvpProfile);
            Sleep(500);
            mainmenu();
        }
        else
        {
            PROFILE profileDummy;
            PROFILE pvpProfile;
            readName("Enter First Name: ", profileDummy.first);
            readName("Enter Middle Name: ", profileDummy.middle);
            readName("Enter Last Name: ", profileDummy.last);
            if (CheckIfProfileExist(profileDummy) == 1)
            {

                pvpProfile = LoadProfileData(profileDummy);
                if (strcmp(profile.first, pvpProfile.first) == 0 && strcmp(profile.middle, pvpProfile.middle) == 0 && strcmp(profile.last, pvpProfile.last) == 0)
                {
                    msg("THIS THE CURRENT USED PROFILE CHOOSE ANOTHER ONE\n", RED, BOLD, "");
                    Sleep(1000);
                    mainmenu();
                }
                playPVP(&game, &profile, &pvpProfile);
                Sleep(500);
                mainmenu();
            }
            else
            {
                msg("PROFILE DONT EXISTS\n", RED, BOLD, "");
                Sleep(1000);
                mainmenu();
            }
        }
    }
    else if (chooice == 2)
    {
        playPVC(&game, &profile);
        Sleep(500);
        mainmenu();
    }
    else if (chooice == 3)
    {
        msg("Enter Game Id[0-9999]: ", BLUE, BOLD, "");
        int id = readInt(0, 9999);
        if (loadGame(id, &game))
        {
            playLoadedGame(&game);
        }
        else
        {
            msg("GAME DONT EXISTS\n", RED, BOLD, "");
            Sleep(500);
        }
        mainmenu();
    }
    else if (chooice == 4)
    {
        leadboard();
    }
    else if (chooice == 5)
    {
        displayRules();
        mainmenu();
    }
    else if (chooice == 6)
    {
        msg("GAME CLOSING!\n", RED, BOLD, NONE);
        Sleep(1000);
        exit(0);
    }
}

void bootmenu()
{
    clearScreen();
    msg("Choose Option: \n", RED, BOLD, BG_WHITE);
    msg("[1] Create New Profile\n", BLUE, BOLD, NONE);
    msg("[2] Load Profile\n", BLUE, BOLD, NONE);
    if (readInt(1, 2) == 1)
    {
        profile = createProfile();
        mainmenu();
    }
    else
    {
        PROFILE profileDummy;
        readName("Enter First Name: ", profileDummy.first);
        readName("Enter Middle Name: ", profileDummy.middle);
        readName("Enter Last Name: ", profileDummy.last);
        if (CheckIfProfileExist(profileDummy) == 1)
        {

            profile = LoadProfileData(profileDummy);
            mainmenu();
        }
        else
        {
            msg("PROFILE DONT EXISTS\n", RED, BOLD, "");
            Sleep(1000);
            bootmenu();
        }
    }
}

int main()
{
    srand((unsigned)time(NULL));
    bootmenu();
    return 0;
}