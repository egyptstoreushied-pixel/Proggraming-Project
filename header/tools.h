#ifndef TOOLS_H
#define TOOLS_H
#include "game.h"

void readLine(char *buffer, int size);
int readInt(int min, int max);
int checkName(char *name);
void readName(char *prompt, char *out);
void clearScreen();
DATE_1 getDate();
int checkCommand(char *command);
#endif