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
#include "score.h"
#include <ctype.h>

void RestartPVP(GAME *game, PROFILE *p1, PROFILE *p2);
void RestartPVC(GAME *game, PROFILE *p1);

void initializeBoard(char Board[ROWS][COLS])
{
    for (int r = 0; r < ROWS; r++)
    {
        for (int c = 0; c < COLS; c++)
        {
            Board[r][c] = EMPTY; /* EMPTY is ' ' in game.h */
        }
    }
}

int REDO(GAME *game)
{
    if (game->RedoTop == 0)
    {
        msg("REDO STACK IS EMPTY\n", RED, BOLD, "");
        Sleep(300);
        return 0;
    }
    game->RedoTop -= 1;
    MOVE m = game->Redo[game->RedoTop];
    game->Board[m.Row][m.Col] = m.Piece;
    game->Undo[game->UndoTop] = m;
    game->UndoTop += 1;
    game->Moves += 1;
    game->Turn = (m.Piece == P1_PIECE) ? 2 : 1;
    game->Score1 = calculateP1Score(game->Board);
    game->Score2 = calculateP2Score(game->Board);
    return SUCCESS;
}

int UNDO(GAME *game)
{
    if (game->UndoTop == 0)
    {
        msg("UNDO STACK IS EMPTY\n", RED, BOLD, "");
        Sleep(300);
        return 0;
    }
    game->UndoTop -= 1;
    MOVE m = game->Undo[game->UndoTop];
    game->Board[m.Row][m.Col] = EMPTY;
    game->Redo[game->RedoTop] = m;
    game->RedoTop += 1;
    game->Moves -= 1;
    game->Turn = (m.Piece == P1_PIECE) ? 1 : 2;
    game->Score1 = calculateP1Score(game->Board);
    game->Score2 = calculateP2Score(game->Board);
    return SUCCESS;
}

int Gravity(char Board[ROWS][COLS], int colum)
{
    int i;
    for (i = ROWS - 1; i >= 0; i--)
    {
        if (Board[i][colum] == EMPTY)
        {
            return i;
        }
    }
    return FAILED_1;
}

int playMove(GAME *game)
{
    msg("Pick: ", BLUE, "", "");
    char move_c[32];
    readLine(move_c, sizeof(move_c));
    int cmd = checkCommand(move_c);
    if (cmd >= 1 && cmd <= 7)
    {
        int row = Gravity(game->Board, cmd - 1);
        if (row != FAILED_1)
        {
            game->Board[row][cmd - 1] = (game->Turn == 1) ? P1_PIECE : P2_PIECE;
            game->Moves += 1;
            MOVE playedMove;
            playedMove.Row = row;
            playedMove.Col = cmd - 1;
            playedMove.Piece = game->Board[row][cmd - 1];
            game->Undo[game->UndoTop] = playedMove;
            game->UndoTop += 1;
            game->RedoTop = 0;
            game->Turn = (game->Turn == 1) ? 2 : 1;
            game->Score1 = calculateP1Score(game->Board);
            game->Score2 = calculateP2Score(game->Board);
            clearScreen();
            displayGame(*game);
            displayLowerHeader();
        }
        else
        {
            msg("Colum Full\n", RED, BOLD, "");
            Sleep(1000);
            clearScreen();
            displayGame(*game);
            displayLowerHeader();
            playMove(game);
        }
    }
    else if (cmd == 'S')
    {
        saveGame(game);
    }
    else if (cmd == 'R')
    {
        REDO(game);
        clearScreen();
        displayGame(*game);
        displayLowerHeader();
    }
    else if (cmd == 'U')
    {
        UNDO(game);
        clearScreen();
        displayGame(*game);
        displayLowerHeader();
    }
    else if (cmd == 'Q')
    {
        return 0;
    }
    else if (cmd == 'N')
    {
        RestartPVP(game, &game->p1, &game->p2);
    }
    else
    {
        msg("PICK VAILD OPTION\n", RED, BOLD, "");
    }
    return 1;
}

int pickRandomCol(GAME *game)
{
    int col;
    do
    {
        col = rand() % COLS;
    } while (game->Board[0][col] != EMPTY);

    return col;
}

int playMovePVC(GAME *game)
{
    if (game->Turn == 2)
    {
        int col = pickRandomCol(game);
        int row = Gravity(game->Board, col);
        game->Board[row][col] = P2_PIECE;
        game->Moves += 1;

        MOVE playedMove;
        playedMove.Row = row;
        playedMove.Col = col;
        playedMove.Piece = P2_PIECE;
        game->Undo[game->UndoTop] = playedMove;
        game->UndoTop += 1;
        game->RedoTop = 0;

        game->Turn = 1;
        game->Score1 = calculateP1Score(game->Board);
        game->Score2 = calculateP2Score(game->Board);
        clearScreen();
        displayGame(*game);
        displayLowerHeader();
    }
    else
    {
        msg("Pick: ", BLUE, "", "");
        char move_c[32];
        readLine(move_c, sizeof(move_c));
        int cmd = checkCommand(move_c);
        if (cmd >= 1 && cmd <= 7)
        {
            int row = Gravity(game->Board, cmd - 1);
            if (row != FAILED_1)
            {
                game->Board[row][cmd - 1] = (game->Turn == 1) ? P1_PIECE : P2_PIECE;
                game->Moves += 1;
                game->Turn = (game->Turn == 1) ? 2 : 1;
                game->UndoTop += 1;
                game->RedoTop = 0;
                game->Score1 = calculateP1Score(game->Board);
                game->Score2 = calculateP2Score(game->Board);
                clearScreen();
                displayGame(*game);
                displayLowerHeader();
            }
            else
            {
                msg("Colum Full\n", RED, BOLD, "");
                Sleep(1000);
                clearScreen();
                displayGame(*game);
                displayLowerHeader();
                playMove(game);
            }
        }
        else if (cmd == 'S')
        {
            saveGame(game);
        }
        else if (cmd == 'U')
        {
            if (game->UndoTop >= 2)
            {
                UNDO(game);
                UNDO(game);
            }
            else
            {
                msg("UNO STACK UMPTY\n", RED, BOLD, "");
                Sleep(1000);
            }
            clearScreen();
            displayGame(*game);
            displayLowerHeader();
        }
        else if (cmd == 'R')
        {
            if (game->RedoTop >= 2)
            {
                REDO(game);
                REDO(game);
            }
            else
            {
                msg("NOTHING TO REDO\n", RED, BOLD, "");
                Sleep(1000);
            }
            clearScreen();
            displayGame(*game);
            displayLowerHeader();
        }
        else if (cmd == 'Q')
        {
            return 0;
        }
        else if (cmd == 'N')
        {
            RestartPVC(game, &game->p1);
        }
        else
        {
            msg("PICK VAILD OPTION\n", RED, BOLD, "");
        }
    }
    return 1;
}

void draw(GAME *game)
{
    msg("DRAW\n", BLUE, BOLD, "");
    char msg[] = "Draw";
    saveGameHistory(game, msg);
    updatePlayerStats(&game->p1, game->Score1, 0);
    updatePlayerStats(&game->p2, game->Score2, 0);
}
void p1Win(GAME *game)
{
    msg("Player 1 Won\n", BLUE, BOLD, "");
    char msg[] = "Player 1 Won";
    saveGameHistory(game, msg);
    updatePlayerStats(&game->p1, game->Score1, 1);
    updatePlayerStats(&game->p2, game->Score2, -1);
}
void p2Win(GAME *game)
{
    msg("Player 2 Won\n", BLUE, BOLD, "");
    char msg[] = "Player 2 Won";
    saveGameHistory(game, msg);
    updatePlayerStats(&game->p1, game->Score1, -1);
    updatePlayerStats(&game->p2, game->Score2, 1);
}
void ComputerWon(GAME *game)
{
    msg("Player 2 [CPU] Won\n", BLUE, BOLD, "");
    char msg[] = "Player 2 Won";
    saveGameHistory(game, msg);
    updatePlayerStats(&game->p1, game->Score1, -1);
}

void RestartPVP(GAME *game, PROFILE *p1, PROFILE *p2)
{
    game->Mode = 1;
    game->Date = getDate();
    game->p1 = *p1;
    game->p2 = *p2;
    game->Score1 = 0;
    game->Score2 = 0;
    game->Moves = 0;
    game->Turn = 1;
    game->UndoTop = 0;
    game->RedoTop = 0;
    initializeBoard(game->Board);
    displayGame(*game);
    displayLowerHeader();
    while (game->Moves != MAX_MOVES)
    {
        if (playMove(game) == 0)
        {
            return;
        }
    }
    removeGameSave(game);
    if (game->Score1 == game->Score2)
    {
        draw(game);
    }
    else if (game->Score1 > game->Score2)
    {
        p1Win(game);
    }
    else if (game->Score1 < game->Score2)
    {
        p2Win(game);
    }
}

void RestartPVC(GAME *game, PROFILE *p1)
{
    game->Mode = 2;
    game->Date = getDate();
    game->p1 = *p1;
    game->Score1 = 0;
    game->Score2 = 0;
    game->Moves = 0;
    game->Turn = 1;
    game->UndoTop = 0;
    game->RedoTop = 0;
    initializeBoard(game->Board);
    displayGame(*game);
    displayLowerHeader();
    while (game->Moves != MAX_MOVES)
    {
        if (playMovePVC(game) == 0)
        {
            return;
        }
    }
    removeGameSave(game);
    if (game->Score1 == game->Score2)
    {
        draw(game);
    }
    else if (game->Score1 > game->Score2)
    {
        p1Win(game);
    }
    else if (game->Score1 < game->Score2)
    {
        ComputerWon(game);
    }
}

void playPVP(GAME *game, PROFILE *p1, PROFILE *p2)
{
    game->Id = generateGameId();
    game->Mode = 1;
    game->Date = getDate();
    game->p1 = *p1;
    game->p2 = *p2;
    game->Score1 = 0;
    game->Score2 = 0;
    game->Moves = 0;
    game->Turn = 1;
    game->UndoTop = 0;
    game->RedoTop = 0;
    initializeBoard(game->Board);
    displayGame(*game);
    displayLowerHeader();
    while (game->Moves != MAX_MOVES)
    {
        if (playMove(game) == 0)
        {
            return;
        }
    }
    removeGameSave(game);
    if (game->Score1 == game->Score2)
    {
        draw(game);
    }
    else if (game->Score1 > game->Score2)
    {
        p1Win(game);
    }
    else if (game->Score1 < game->Score2)
    {
        p2Win(game);
    }
}

void playPVC(GAME *game, PROFILE *p1)
{
    game->Id = generateGameId();
    game->Mode = 2;
    game->Date = getDate();
    game->p1 = *p1;
    game->Score1 = 0;
    game->Score2 = 0;
    game->Moves = 0;
    game->Turn = 1;
    game->UndoTop = 0;
    game->RedoTop = 0;
    initializeBoard(game->Board);
    displayGame(*game);
    displayLowerHeader();
    while (game->Moves != MAX_MOVES)
    {
        if (playMovePVC(game) == 0)
        {
            return;
        }
    }
    removeGameSave(game);
    if (game->Score1 == game->Score2)
    {
        draw(game);
    }
    else if (game->Score1 > game->Score2)
    {
        p1Win(game);
    }
    else if (game->Score1 < game->Score2)
    {
        ComputerWon(game);
    }
}

void playLoadedGame(GAME *game)
{
    displayGame(*game);
    displayLowerHeader();
    if (game->Mode == 1)
    {
        while (game->Moves != MAX_MOVES)
        {
            if (playMove(game) == 0)
            {
                return;
            }
        }
        removeGameSave(game);
        if (game->Score1 == game->Score2)
        {
            draw(game);
        }
        else if (game->Score1 > game->Score2)
        {
            p1Win(game);
        }
        else if (game->Score1 < game->Score2)
        {
            p2Win(game);
        }
    }
    else
    {
        while (game->Moves != MAX_MOVES)
        {
            if (playMovePVC(game) == 0)
            {
                return;
            }
        }
        removeGameSave(game);
        if (game->Score1 == game->Score2)
        {
            draw(game);
        }
        else if (game->Score1 > game->Score2)
        {
            p1Win(game);
        }
        else if (game->Score1 < game->Score2)
        {
            ComputerWon(game);
        }
    }
}