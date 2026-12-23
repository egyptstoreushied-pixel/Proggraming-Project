#include "game.h"
#include <stdio.h>
#include <stdlib.h>
#include "profile.h"
#include <string.h>
#include "ui.h"

int CheckIfProfileExist(PROFILE profile)
{
    FILE *file = fopen("Data/players.txt", "r");
    if(file == NULL)
    {
        msg("ERROR Reading PROFILE", RED,BOLD,"");
    }
    char line[255];
    while (fgets(line,sizeof(line),file) != NULL)
    {
        char first[MAX_NAME_LEN];
        char middle[MAX_NAME_LEN];
        char last[MAX_NAME_LEN];
        sscanf(line, "%s %s %s",&first, &middle,&last);
        if(strcmp(profile.first, first) == 0 && strcmp(profile.middle, middle) == 0 && strcmp(profile.last, last) == 0)
        {
            return 1;
        }
    }
    return 0;
    
}

void SaveProfile(PROFILE profile)
{
    FILE *file = fopen("Data/players.txt", "a");
    if(file == NULL)
    {
        msg("ERROR SAVING PROFILE", RED,BOLD,"");
    }
    fprintf(file, "%s %s %s %d %d %d %d %d %d\n", profile.first, profile.middle, profile.last, profile.age, profile.matches, profile.wins, profile.draws, profile.losses, profile.highest);
    fclose(file);
}

PROFILE LoadProfileData(PROFILE profile)
{
    FILE *file = fopen("Data/players.txt", "r");
    if(file == NULL)
    {
        msg("ERROR Reading PROFILE", RED,BOLD,"");
    }
    char line[255];
    while (fgets(line,sizeof(line),file) != NULL)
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
        if (sscanf(line,"%s %s %s %d %d %d %d %d %d",&first,&middle,&last,&age,&matches,&wins,&draws,&losses,&highest) == 9)
        {
            if(strcmp(profile.first, first) == 0 && strcmp(profile.middle, middle) == 0 && strcmp(profile.last, last) == 0)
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