#ifndef TYPES_H
#define TYPES_H

#define BOARD_ROWS 20
#define BOARD_COLS 10
#define MAX_NAME_LEN 16
#define MAX_HIGHSCORES 10

// Wynik pojedyńczego gracza
typedef struct {
    char playerName[MAX_NAME_LEN];
    int score;
    int level;
    int linesCleared;
    int playTimeSeconds;
} highScoreEntry;

// Struktura definiująca stan rozgrywki
typedef struct {
    int board[BOARD_ROWS][BOARD_COLS];
    int currentPiece;
    int currentRotation;
    int currentX;
    int currentY;
    int nextPiece;
    
    int score;
    int level;
    int linesCleared;
    int elapsedSeconds;
    
    int isPaused;
    int isGameOver;
} gameState;

#endif