#ifndef UI_H
#define UI_H

#define RESET   "\033[0m"
#define RED     "\033[31m"
#define BLUE    "\033[34m"
#define WHITE   "\033[97m"
#define YELLOW  "\033[93m"  
#define BOLD    "\033[1m"

#define DIM       "\033[2m"
#define ITALIC    "\033[3m"   
#define UNDERLINE "\033[4m"
#define REVERSE   "\033[7m" 

#define BG_RED    "\033[41m"
#define BG_BLUE   "\033[44m"
#define BG_WHITE  "\033[47m"
#define NONE ""

#define SCREEN_WIDTH 120

#include "game.h"

void msg(char *msg, char *color, char*style, char*bg);
void msgf(char *color, char *style, char *bg, const char *format, ...);
void displayBoard(char Board[ROWS][COLS]);
void displayGame(GAME game);
void displayLowerHeader();
void displayRules();

#endif
