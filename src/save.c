#include "game.h"
#include <stdio.h>
#include <stdlib.h>
#include "profile.h"
#include <string.h>
#include "tools.h"
#include "ui.h"

int CheckIfProfileExist(PROFILE profile)
{
    FILE *file = fopen("Data/players.txt", "r");
    if (file == NULL)
    {
        msg("ERROR Reading PROFILE", RED, BOLD, "");
    }
    char line[255];
    while (fgets(line, sizeof(line), file) != NULL)
    {
        char first[MAX_NAME_LEN];
        char middle[MAX_NAME_LEN];
        char last[MAX_NAME_LEN];
        sscanf(line, "%s %s %s", &first, &middle, &last);
        if (strcmp(profile.first, first) == 0 && strcmp(profile.middle, middle) == 0 && strcmp(profile.last, last) == 0)
        {
            return 1;
        }
    }
    return 0;
}

int checkIfGameIdTaken(int id)
{
    // checking from still not finshied games
    char path[64];
    sprintf(path, "Data/Games/game_%d.txt", id);
    FILE *file = fopen(path, "r");
    if (file == NULL)
    {
        // checking from finished games
        file = fopen("Data/history.txt", "r");
        if (file == NULL)
            return 0;

        char line[256];
        while (fgets(line, sizeof line, file) != NULL)
        {
            int lineId;
            if (sscanf(line, "%d", &lineId) == 1 && lineId == id)
            {
                fclose(file);
                return 1;
            }
        }
        fclose(file);
        return 0;
    }
    else
    {
        return 1;
    }
}

void SaveProfile(PROFILE profile)
{
    FILE *file = fopen("Data/players.txt", "a");
    if (file == NULL)
    {
        msg("ERROR SAVING PROFILE", RED, BOLD, "");
    }
    fprintf(file, "%s %s %s %d %d %d %d %d %d\n", profile.first, profile.middle, profile.last, profile.age, profile.matches, profile.wins, profile.draws, profile.losses, profile.highest);
    fclose(file);
}

PROFILE LoadProfileData(PROFILE profile)
{
    FILE *file = fopen("Data/players.txt", "r");
    if (file == NULL)
    {
        msg("ERROR Reading PROFILE", RED, BOLD, "");
    }
    char line[255];
    while (fgets(line, sizeof(line), file) != NULL)
    {
        char first[MAX_NAME_LEN];
        char middle[MAX_NAME_LEN];
        char last[MAX_NAME_LEN];
        int age;
        int matches;
        int wins;
        int draws;
        int losses;
        int highest;
        if (sscanf(line, "%s %s %s %d %d %d %d %d %d", &first, &middle, &last, &age, &matches, &wins, &draws, &losses, &highest) == 9)
        {
            if (strcmp(profile.first, first) == 0 && strcmp(profile.middle, middle) == 0 && strcmp(profile.last, last) == 0)
            {
                PROFILE loadedProfile;
                strcpy(loadedProfile.first, first);
                strcpy(loadedProfile.middle, middle);
                strcpy(loadedProfile.last, last);
                loadedProfile.age = age;
                loadedProfile.matches = matches;
                loadedProfile.wins = wins;
                loadedProfile.draws = draws;
                loadedProfile.losses = losses;
                loadedProfile.highest = highest;
                fclose(file);
                return loadedProfile;
            }
        }
    }
    fclose(file);
    return profile;
}

int generateGameId()
{
    int id;
    do
    {
        id = 1000 + rand() % 9000;
    } while (checkIfGameIdTaken(id));

    return id;
}

void saveGameHistory(GAME *game, char *result)
{
    FILE *file = fopen("Data/history.txt", "a");
    DATE_1 d = getDate();
    if (file == NULL)
    {
        msg("ERROR Reading PROFILE", RED, BOLD, "");
        return;
    }
    fprintf(file, "%d|%02d/%02d/%04d %02d:%02d|%s|%s %s %s|%d|%s %s %s|%d|%s\n",
            game->Id,
            d.Day, d.Month, d.Year, d.Hour, d.Minute,
            game->Mode == PVP ? "PvP" : "PvC",
            game->p1.first, game->p1.middle, game->p1.last, game->Score1,
            game->p2.first, game->p2.middle, game->p2.last, game->Score2,
            result);
    fclose(file);
}

int loadAllProfiles(PROFILE list[], int max)
{
    FILE *file = fopen("Data/players.txt", "r");
    if (file == NULL)
        return 0;

    int count = 0;
    char line[256];
    while (count < max && fgets(line, sizeof line, file) != NULL)
    {
        PROFILE p;
        if (sscanf(line, "%19s %19s %19s %d %d %d %d %d %d",
                   p.first, p.middle, p.last, &p.age,
                   &p.matches, &p.wins, &p.draws, &p.losses, &p.highest) == 9)
        {
            list[count] = p;
            count++;
        }
    }
    fclose(file);
    return count;
}

void saveAllProfiles(PROFILE list[], int count)
{
    FILE *file = fopen("Data/players.txt", "w");
    if (file == NULL)
        return;

    for (int i = 0; i < count; i++)
    {
        fprintf(file, "%s %s %s %d %d %d %d %d %d\n",
                list[i].first, list[i].middle, list[i].last, list[i].age,
                list[i].matches, list[i].wins, list[i].draws, list[i].losses,
                list[i].highest);
    }
    fclose(file);
}

void updatePlayerStats(PROFILE *player, int score, int result) // 1 mean won , 0 draw , -1 lose
{
    PROFILE list[MAX_PROFILES];
    int count = loadAllProfiles(list, MAX_PROFILES);

    for (int i = 0; i < count; i++)
    {
        if (strcmp(list[i].first, player->first) == 0 &&
            strcmp(list[i].middle, player->middle) == 0 &&
            strcmp(list[i].last, player->last) == 0)
        {
            list[i].matches++;
            if (result == 1)
                list[i].wins++;
            else if (result == -1)
                list[i].losses++;
            else
                list[i].draws++;

            if (score > list[i].highest)
                list[i].highest = score;

            *player = list[i];
            break;
        }
    }

    saveAllProfiles(list, count);
}

int saveGame(GAME *game)
{
    if (game->Moves == 0)
    {
        msg("CANT SAVE EMPTY GAME\n", RED, BOLD, "");
        return 0;
    }
    char filePath[255];
    sprintf(filePath, "Data/Games/game_%d.txt", game->Id);
    FILE *file = fopen(filePath, "w");
    if (file == NULL)
        return 0;
    DATE_1 d = getDate();
    fprintf(file, "GAME_ID: %d\n", game->Id);
    fprintf(file, "DATE: %02d/%02d/%04d %02d:%02d\n", d.Day, d.Month, d.Year, d.Hour, d.Minute);
    fprintf(file, "MODE: %s\n", game->Mode == PVP ? "PvP" : "PvC");
    fprintf(file, "TURN: %d\n", game->Turn);
    fprintf(file, "P1: %s %s %s\n", game->p1.first, game->p1.middle, game->p1.last);
    fprintf(file, "P2: %s %s %s\n", game->p2.first, game->p2.middle, game->p2.last);
    fprintf(file, "P1_SCORE: %d\n", game->Score1);
    fprintf(file, "P2_SCORE: %d\n", game->Score2);
    fprintf(file, "BOARD:\n");

    for (int r = 0; r < ROWS; r++)
    {
        for (int c = 0; c < COLS; c++)
        {
            char cell = game->Board[r][c];
            fputc(cell == EMPTY ? '.' : cell, file);
        }
        fputc('\n', file);
    }

    fclose(file);
    return 1;
}

void removeGameSave(GAME *game)
{
    char filePath[255];
    sprintf(filePath, "Data/Games/game_%d.txt", game->Id);
    FILE *file = fopen(filePath, "w");
    if (file == NULL)
        return;
    fclose(file);
    remove(filePath);
}