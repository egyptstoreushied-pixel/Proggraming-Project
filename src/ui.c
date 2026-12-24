#include "ui.h"
#include <stdio.h> 
#include "game.h"
#include <string.h>
#include <tools.h>
#include <stdarg.h>

void msg(char *msg, char *color, char*style,char*bg)
{
    printf("%s%s%s%s%s",color,style,bg,msg, RESET);
}
void msgf(char *color, char *style, char *bg, const char *format, ...)
{
    va_list args;
    va_start(args, format);              /* start reading the extra values */

    printf("%s%s%s", color, style, bg);  /* switches on */
    vprintf(format, args);               /* printf, but with the values from "..." */
    printf("%s", RESET);                 /* everything off */

    va_end(args);                        /* finish reading */
}

void printCommand(const char *key, const char *label)
{
    msgf(YELLOW, BOLD, NONE, "[%s]", key);
    msgf(WHITE, NONE, NONE, " %-9s", label);
}

void displayLowerHeader()
{
    printf("  ");
    msg("===============================================", RED, NONE, NONE);
    printf("\n  ");

    printCommand("1-7", "Drop");
    printCommand("U", "Undo");
    printCommand("R", "Redo");
    printf("\n  ");

    printCommand("N", "Restart");
    printCommand("S", "Save");
    printCommand("Q", "Quit");
    printf("\n  ");

    msg("===============================================", RED, NONE, NONE);
    printf("\n\n");
}

void displayBoard(char Board[ROWS][COLS])
{
    int r, c;

    printf("\n    ");
    for (c = 0; c < COLS; c++)
    {
        msgf(YELLOW, BOLD, NONE, "%d   ", c + 1);
    }
    printf("\n");

    for (r = 0; r < ROWS; r++)
    {
        printf("  ");
        msg("+---+---+---+---+---+---+---+", RED, NONE, NONE);
        printf("\n  ");

        for (c = 0; c < COLS; c++)
        {
            msg("|", RED, NONE, NONE);
            msgf(WHITE, BOLD, NONE, " %c ", Board[r][c]);
        }
        msg("|", RED, NONE, NONE);
        printf("\n");
    }

    printf("  ");
    msg("+---+---+---+---+---+---+---+", RED, NONE, NONE);
    printf("\n\n");
}

void displayGame(GAME game)
{
    clearScreen();
    msgf(YELLOW,BOLD,NONE,"Game Id: %d \n", game.Id);
    if(game.Mode == 1)
    {
        msg("Game Mode : PVP\n",YELLOW,BOLD,NONE);
    }
    else
    {
        msg("Game Mode : PVC\n",YELLOW,BOLD,NONE);
    }
    msgf(YELLOW,BOLD,NONE,"Player 1 Score: %d \n", game.Score1);
    msgf(YELLOW,BOLD,NONE,"Player 2 Score: %d \n", game.Score2);
    displayBoard(game.Board);
    
}