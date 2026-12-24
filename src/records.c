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

void playerSearch()
{
    clearScreen();
    PROFILE player;
    msg("                 SEARCH PLAYER BY NAME                 \n", WHITE, BOLD, BG_BLUE);
    readName("Enter First Name: ", player.first);
    readName("Enter Middle Name: ", player.middle);
    readName("Enter Last Name: ", player.last);
    PROFILE profiles[MAX_PROFILES];
    int count = loadAllProfiles(profiles, MAX_PROFILES);
    int index = -1;
    for (int i = 0; i < count; i++)
    {
        if (strcmp(profiles[i].first, player.first) == 0 &&
            strcmp(profiles[i].middle, player.middle) == 0 &&
            strcmp(profiles[i].last, player.last) == 0)
        {
            index = i;
            break;
        }
    }

    if (index == -1)
    {
        msg("PLAYER NOT FOUND\n", RED, BOLD, NONE);
        Sleep(500);
        return;
    }
    player = profiles[index];
    char fullName[MAX_FULL_NAME_LEN];
    sprintf(fullName, "%s %s %s", player.first, player.middle, player.last);
    printf("\n");
    msgf(BLUE, BOLD, NONE, "%s %s %s, Age %d\n", player.first, player.middle, player.last, player.age);
    msgf(WHITE, NONE, NONE, "Matches: %d   W-L-D: %d-%d-%d   Highest Score: %d\n\n",
         player.matches, player.wins, player.losses, player.draws, player.highest);
    msgf(YELLOW, BOLD, NONE, "%-6s %-17s %-4s %-32s %-9s %s\n",
         "ID", "Date & Time", "Mode", "Opponent", "Score", "Outcome");
    FILE *file = fopen("Data/history.txt", "r");
    if (file != NULL)
    {
        char line[512];
        while (fgets(line, sizeof line, file) != NULL)
        {
            int id, s1, s2;
            char when[20], mode[8], p1[MAX_FULL_NAME_LEN], p2[MAX_FULL_NAME_LEN], result[32];

            if (sscanf(line, "%d|%19[^|]|%7[^|]|%98[^|]|%d|%98[^|]|%d|%31[^\r\n]",
                       &id, when, mode, p1, &s1, p2, &s2, result) != 8)
                continue;

            int isP1 = strcmp(p1, fullName) == 0;
            int isP2 = strcmp(p2, fullName) == 0;
            if (!isP1 && !isP2)
                continue;

            int mine = isP1 ? s1 : s2;
            int theirs = isP1 ? s2 : s1;
            const char *outcome = (mine > theirs) ? "Win" : (mine < theirs) ? "Loss"
                                                                            : "Draw";

            char score[16];
            sprintf(score, "%d-%d", mine, theirs);

            msgf(WHITE, NONE, NONE, "%-6d %-17s %-4s %-32s %-9s %s\n",
                 id, when, mode, isP1 ? p2 : p1, score, outcome);
        }
        fclose(file);
        msg("Press Enter to go back...", BLUE, BOLD, NONE);
        getchar();
        return;
    }
    msg("No completed matches yet.\n", WHITE, NONE, NONE);
    msg("Press Enter to go back...", BLUE, BOLD, NONE);
    getchar();
    return;
}

void highestScore()
{
    clearScreen();
    msg("                 HIGHEST SCORE RECORD                  \n", WHITE, BOLD, BG_BLUE);

    FILE *file = fopen("Data/history.txt", "r");
    if (file == NULL)
    {
        msg("No completed matches yet.\n", WHITE, NONE, NONE);
        return;
    }
    char line[512];
    int id, s1, s2;
    char when[20], mode[8], p1[MAX_FULL_NAME_LEN], p2[MAX_FULL_NAME_LEN], result[32];
    int best = -1;
    int bestIndex[99];
    int z = 0;
    int i = 0;
    while (fgets(line, sizeof(line), file) != NULL)
    {
        sscanf(line, "%d|%19[^|]|%7[^|]|%98[^|]|%d|%98[^|]|%d|%31[^\r\n]",
               &id, when, mode, p1, &s1, p2, &s2, result);
        if (s1 > s2)
        {
            if (s1 > best)
            {
                best = s1;
                bestIndex[z] = i;
                z++;
            }
            else if (s1 == best)
            {
                bestIndex[z] = i;
                z++;
            }
        }
        else
        {
            if (s2 > best)
            {
                best = s1;
                bestIndex[z] = i;
                z++;
            }
            else if (s2 == best)
            {
                bestIndex[z] = i;
                z++;
            }
        }
        i++;
    }
    msgf(YELLOW, BOLD, "", "Record Best: %d\n", best);
    msg("Player                           Game ID  Opponent                         Date & Time\n", WHITE, BOLD, BG_BLUE);
    rewind(file);
    while (fgets(line, sizeof(line), file) != NULL)
    {
        sscanf(line, "%d|%19[^|]|%7[^|]|%98[^|]|%d|%98[^|]|%d|%31[^\r\n]",
               &id, when, mode, p1, &s1, p2, &s2, result);

        if (strcmp(p1, "Computer") != 0 && s1 == best)
            msgf(WHITE, "", "", "%-32s %-8d %-32s %s\n", p1, id, p2, when);

        if (strcmp(p2, "Computer") != 0 && s2 == best)
            msgf(WHITE, "", "", "%-32s %-8d %-32s %s\n", p2, id, p1, when);
    }
    fclose(file);
    msg("Press Enter to go back...", BLUE, BOLD, NONE);
    getchar();
}

void recentMatches()
{
    clearScreen();
    msg("                 RECENT MATCHES                  \n", WHITE, BOLD, BG_BLUE);
    char last[5][512];
    int count = 0;
    char line[512];

    FILE *file = fopen("Data/history.txt", "r");
    if (file == NULL)
    {
        msg("No completed matches yet.\n", WHITE, NONE, NONE);
        return;
    }
    int id, s1, s2;
    char when[20], mode[8], p1[MAX_FULL_NAME_LEN], p2[MAX_FULL_NAME_LEN], result[32];
    while (fgets(line, sizeof(line), file) != NULL)
    {
        strcpy(last[count % 5], line); // the % will make it only hold 0 1 2 3 4  so each new cycle will earse the previous giving us the last 5 lines increase for more recent matches
        count++;
    }
    fclose(file);
    int limit = (count < 5) ? count : 5;
    for (int k = 0; k < limit; k++)
    {
        int slot = (count - 1 - k) % 5;
        if (sscanf(last[slot], "%d|%19[^|]|%7[^|]|%98[^|]|%d|%98[^|]|%d|%31[^\r\n]",
                   &id, when, mode, p1, &s1, p2, &s2, result) != 8)
            continue;

        msgf(WHITE, "", "", "%-6d %-17s %-4s %-32s %-4d %-32s %-4d %s\n",
             id, when, mode, p1, s1, p2, s2, result);
    }
    msg("Press Enter to go back...", BLUE, BOLD, NONE);
    getchar();
}

void dateSearch()
{
    clearScreen();
    int day;
    int month;
    int year;
    msg("Enter day: ", BLUE, BOLD, NONE);
    day = readInt(1, 31);
    msg("Enter Month: ", BLUE, BOLD, NONE);
    month = readInt(1, 12);
    msg("Enter Year: ", BLUE, BOLD, NONE);
    year = readInt(2000, 2030);
    clearScreen();
    msg("                 MATCHES IN THIS DAY                  \n", WHITE, BOLD, BG_BLUE);
    char line[6767];
    FILE *file = fopen("Data/history.txt", "r");
    if (file == NULL)
    {
        msg("No completed matches yet.\n", WHITE, NONE, NONE);
        return;
    }
    int id;
    char date[20];
    int foundDay;
    int foundMonth;
    int foundYear;
    int s1, s2;
    char mode[8], p1[MAX_FULL_NAME_LEN], p2[MAX_FULL_NAME_LEN], result[32];
    while (fgets(line, sizeof(line), file))
    {
        sscanf(line, "%d|%19[^|]|%7[^|]|%98[^|]|%d|%98[^|]|%d|%31[^\r\n]",
               &id, date, mode, p1, &s1, p2, &s2, result);

        if (sscanf(date, "%d/%d/%d", &foundDay, &foundMonth, &foundYear) == 3 &&
            foundDay == day && foundMonth == month && foundYear == year)
        {
            msgf(WHITE, "", "", "%-6d %-17s %-4s %-32s %-4d %-32s %-4d %s\n",
                 id, date, mode, p1, s1, p2, s2, result);
        }
    }
    fclose(file);
    msg("Press Enter to go back...", BLUE, BOLD, NONE);
    getchar();
}