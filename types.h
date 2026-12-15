#ifndef TYPES_H
#define TYPES_H

#define BOARD_ROWS 20
#define BOARD_COLS 10
#define MAX_NAME_LEN 16
#define MAX_HIGHSCORES 10

// Ekrany aplikacji w oknie raylib
typedef enum {
    SCREEN_MENU = 0,
    SCREEN_GAMEPLAY,
    SCREEN_ENTER_NAME,
    SCREEN_RANKING
} gameScreen;

// Wynik pojedynczego gracza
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

    // Pola dodane pod okienko raylib (wpisywanie nicku do rankingu)
    char currentPlayerName[MAX_NAME_LEN];
    int nameCharCount;
} gameState;

#endif