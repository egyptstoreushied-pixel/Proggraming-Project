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
    if(game.Mode == PVP)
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

void displayRules()
{
    clearScreen();
    msg("            HOW TO PLAY & SCORING RULES            \n", WHITE, BOLD, BG_BLUE);
    printf("\n");

    msg("THE GAME\n", YELLOW, BOLD, NONE);
    msg("  - The board has 6 rows and 7 columns.\n", WHITE, NONE, NONE);
    msg("  - Player 1 is X, Player 2 (or the Computer) is O.\n", WHITE, NONE, NONE);
    msg("  - Players take turns dropping a piece into a column (1-7).\n", WHITE, NONE, NONE);
    msg("  - The piece falls to the lowest empty cell in that column.\n", WHITE, NONE, NONE);
    msg("  - The game does NOT stop at the first 4 in a row:\n", WHITE, NONE, NONE);
    msg("    it continues until all 42 cells are full.\n", WHITE, NONE, NONE);
    printf("\n");

    msg("SCORING\n", YELLOW, BOLD, NONE);
    msg("  Chains count horizontally, vertically and diagonally:\n", WHITE, NONE, NONE);
    msg("    4 in a row  =  100 points\n", WHITE, BOLD, NONE);
    msg("    5 in a row  =  150 points\n", WHITE, BOLD, NONE);
    msg("    6 in a row  =  200 points\n", WHITE, BOLD, NONE);
    msg("  A longer chain is worth its full value (not +50).\n", WHITE, NONE, NONE);
    msg("  The player with the highest score at the end wins.\n", WHITE, NONE, NONE);
    printf("\n");

    msg("COMMANDS DURING A GAME\n", YELLOW, BOLD, NONE);
    msg("  [1-7]", YELLOW, BOLD, NONE); msg("  Drop a piece in that column\n", WHITE, NONE, NONE);
    msg("  [U]  ", YELLOW, BOLD, NONE); msg("  Undo the last move\n", WHITE, NONE, NONE);
    msg("  [R]  ", YELLOW, BOLD, NONE); msg("  Redo a move you undid\n", WHITE, NONE, NONE);
    msg("  [N]  ", YELLOW, BOLD, NONE); msg("  Restart the game\n", WHITE, NONE, NONE);
    msg("  [S]  ", YELLOW, BOLD, NONE); msg("  Save the game\n", WHITE, NONE, NONE);
    msg("  [Q]  ", YELLOW, BOLD, NONE); msg("  Quit to the main menu\n", WHITE, NONE, NONE);
    printf("\n");

    msg("Press Enter to go back...", BLUE, BOLD, NONE);
    getchar();
}