#include <stdio.h>
#include "ui.h"
#include "tools.h"
#include "profile.h"

PROFILE profile;

void bootmenu()
{
    msg("Choose Option: \n",RED, BOLD,BG_WHITE);
    msg("[1] Create New Profile\n",BLUE,BOLD,NONE);
    msg("[2] Load Profile\n",BLUE,BOLD,NONE);
    if(readInt(1,2) == 1)
    {
        profile = createProfile();
    }
    else
    {
        
    }

}

int main() {
   
    bootmenu();

    return 0;
}