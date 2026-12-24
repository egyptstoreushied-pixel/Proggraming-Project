#ifndef SCORE_H
#define SCORE_H

int calculateP1Score(char board[ROWS][COLS]);
int calculateP2Score(char board[ROWS][COLS]);
void updatePlayerStats(PROFILE *player, int score, int result);

#endif