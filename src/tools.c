#include "tools.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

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
        nl = '\0';
    }
    else
    {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) { }
    }

}

void readInt(int min,int max)
{

}