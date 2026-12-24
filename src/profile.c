#include "profile.h"
#include "game.h"
#include <stdio.h>
#include "ui.h"
#include "tools.h"
#include <string.h>
#include "save.h"

PROFILE createProfile()
{
    PROFILE profile;

    readName("Enter First Name: ", profile.first);
    readName("Enter Middle Name: ", profile.middle);
    readName("Enter Last Name: ", profile.last);

    msg("Enter Age [5-105]: ", WHITE, BOLD, NONE);
    profile.age = readInt(MIN_AGE, MAX_AGE);

    profile.matches = 0;
    profile.wins = 0;
    profile.draws = 0;
    profile.losses = 0;
    profile.highest = 0;
    if(CheckIfProfileExist(profile) == 0)
    {
        SaveProfile(profile);
    }
    else
    {
        msg("PROFILE ALREADY EXISTS\n", RED,BOLD,"");
        return createProfile();
    }
    return profile;
}



PROFILE loadProfile()
{
    /*
    PROFILE profile;
    readName("Enter First Name: ", profile.first);
    readName("Enter Middle Name: ", profile.middle);
    readName("Enter Last Name: ", profile.last);
    if (CheckIfProfileExist(profile) == 1)
    {
        
        return LoadProfileData(profile);
    }
    else
    {
        msg("PROFILE DONT EXISTS\n", RED,BOLD,"");
        return profile;
    }
        */
}