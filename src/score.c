#include <stdio.h>
#include "ui.h"
#include "tools.h"
#include "profile.h"
#include "save.h"
#include <windows.h>
#include "engine.h"
#include <stdlib.h>
#include <string.h>
#include "game.h"
#include <ctype.h>

int inside(int r, int c)
{
    return r >= 0 && r < ROWS && c >= 0 && c < COLS;
}

int chainPoints(int length)
{
    if (length >= 6)
        return 200;
    if (length == 5)
        return 150;
    if (length == 4)
        return 100;
    return 0;
}

int calculateScore(char board[ROWS][COLS], char piece)
{
    int rowStep[4] = {0, 1, 1, 1};
    int colStep[4] = {1, 0, 1, -1};
    int score = 0;

    for (int r = 0; r < ROWS; r++)
    {
        for (int c = 0; c < COLS; c++)
        {
            if (board[r][c] != piece)
                continue;

            for (int d = 0; d < 4; d++)
            {
                int pr = r - rowStep[d];
                int pc = c - colStep[d];
                if (inside(pr, pc) && board[pr][pc] == piece)
                    continue;

                int length = 0;
                int rr = r, cc = c;
                while (inside(rr, cc) && board[rr][cc] == piece)
                {
                    length++;
                    rr += rowStep[d];
                    cc += colStep[d];
                }

                score += chainPoints(length);
            }
        }
    }
    return score;
}

int calculateP1Score(char board[ROWS][COLS])
{
    return calculateScore(board, P1_PIECE);
}

int calculateP2Score(char board[ROWS][COLS])
{
    return calculateScore(board, P2_PIECE);
}