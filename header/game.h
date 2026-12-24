#ifndef GAME_H
#define GAME_H


#define MAX_NAME_LEN 20
#define MAX_NUMBER 199
#define MAX_FULL_NAME_LEN 99
#define ROWS 6
#define COLS 7
#define MAX_MOVES 42
#define FAILED_1 -1
#define MAX_PROFILES 6767

#define EMPTY    ' '              
#define P1_PIECE 'X'               
#define P2_PIECE 'O'  

#define MIN_AGE 5
#define MAX_AGE 105
#define SUCCESS 6767

#define PVC 2
#define PVP 1


typedef struct 
{
    char first[MAX_NAME_LEN];
    char middle[MAX_NAME_LEN];
    char last[MAX_NAME_LEN];
    int age;
    int matches;
    int wins;
    int draws;
    int losses;
    int highest;


} PROFILE;

typedef struct
{
    int Day;
    int Month;
    int Year;
    int Hour;
    int Minute;
} DATE_1;

typedef struct
{
    int Row;
    int Col;
    char Piece;
} MOVE;


typedef struct 
{
    int Id;
    int Mode; //1 = pvp......2 = pvc
    DATE_1 Date;
    char Board[ROWS][COLS];
    PROFILE p1,p2;
    int Score1;
    int Score2;
    int Turn;
    int Moves;
    MOVE Undo[MAX_MOVES]; int UndoTop;
    MOVE Redo[MAX_MOVES]; int RedoTop;

}GAME;

#endif