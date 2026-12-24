#include "tools.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "ui.h"
#include "game.h"
#include <ctype.h>

void readLine(char *buffer, int size)
{
    if(fgets(buffer, size, stdin) == NULL)
    {
        buffer[0] = '\0';
        clearerr(stdin);
        return;

    }
    char *nl = strchr(buffer, '\n');
    if(nl)
    {
        *nl = '\0';
    }
    else
    {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) { }
    }

}

int readInt(int min, int max)
{
    char buffer[32];

    while (1)
    {
        readLine(buffer, sizeof buffer);
        char *end;
        long digit = strtol(buffer, &end, 10);      

        if (end == buffer || *end != '\0')           
        {
            msg("ENTER ONLY NUMBERS: ", RED, BOLD, BG_WHITE);
        }
        else if (digit > max || digit < min)
        {
            msg("ENTER BETWEEN RANGE: ", RED, BOLD, BG_WHITE);
        }
        else
        {
            return (int)digit;                       
        }
    }
}


void clearScreen()
{
    printf("\033[2J\033[H");
}

void toLowerCase(char *text)
{
    for (int i = 0; text[i] != '\0'; i++)
    {
        text[i] = (char)tolower((unsigned char)text[i]);
    }
}

int checkName(char *name)
{
    if (name[0] == '\0')
    {
        msg("NAME CAN'T BE EMPTY \n", RED, BOLD, BG_WHITE);
        return ERROR;
    }

    int i = 0;
    while (name[i] != '\0')
    {
        if (!isalpha((unsigned char)name[i]))
        {
            msg("NAME CAN ONLY CONTAIN LETTERS \n", RED, BOLD, BG_WHITE);
            return ERROR;
        }
        i++;
    }
    return SUCCESS;
}

void readName(char *prompt, char *out)
{
    char buffer[MAX_NAME_LEN];

    while (1)
    {
        msg(prompt, WHITE, BOLD, NONE);
        readLine(buffer, sizeof buffer);
        if (checkName(buffer) == SUCCESS)
        {
            toLowerCase((char*)&buffer);
            strcpy(out, buffer);
            return;                         
        }
    }
}
