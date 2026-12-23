#include "ui.h"
#include <stdio.h> 
#include  <string.h>

void msg(char *msg, char *color, char*style,char*bg)
{
    printf("%s%s%s%s%s",color,style,bg,msg, RESET);
}