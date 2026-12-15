#include "types.h"
#include "game.h"
#include <stdlib.h>
#include <string.h>

#define NUM_PIECES 7
#define PIECE_SIZE 4

// 7 klasycznych klocków (I, O, T, S, Z, J, L), po 4 rotacje w siatce 4x4
static const int SHAPES[NUM_PIECES][4][PIECE_SIZE][PIECE_SIZE] = {
    // 0: I
    {
        {{0,0,0,0}, {1,1,1,1}, {0,0,0,0}, {0,0,0,0}},
        {{0,0,1,0}, {0,0,1,0}, {0,0,1,0}, {0,0,1,0}},
        {{0,0,0,0}, {0,0,0,0}, {1,1,1,1}, {0,0,0,0}},
        {{0,1,0,0}, {0,1,0,0}, {0,1,0,0}, {0,1,0,0}}
    },
    // 1: O
    {
        {{0,1,1,0}, {0,1,1,0}, {0,0,0,0}, {0,0,0,0}},
        {{0,1,1,0}, {0,1,1,0}, {0,0,0,0}, {0,0,0,0}},
        {{0,1,1,0}, {0,1,1,0}, {0,0,0,0}, {0,0,0,0}},
        {{0,1,1,0}, {0,1,1,0}, {0,0,0,0}, {0,0,0,0}}
    },
    // 2: T
    {
        {{0,1,0,0}, {1,1,1,0}, {0,0,0,0}, {0,0,0,0}},
        {{0,1,0,0}, {0,1,1,0}, {0,1,0,0}, {0,0,0,0}},
        {{0,0,0,0}, {1,1,1,0}, {0,1,0,0}, {0,0,0,0}},
        {{0,1,0,0}, {1,1,0,0}, {0,1,0,0}, {0,0,0,0}}
    },
    // 3: S
    {
        {{0,1,1,0}, {1,1,0,0}, {0,0,0,0}, {0,0,0,0}},
        {{0,1,0,0}, {0,1,1,0}, {0,0,1,0}, {0,0,0,0}},
        {{0,0,0,0}, {0,1,1,0}, {1,1,0,0}, {0,0,0,0}},
        {{1,0,0,0}, {1,1,0,0}, {0,1,0,0}, {0,0,0,0}}
    },
    // 4: Z
    {
        {{1,1,0,0}, {0,1,1,0}, {0,0,0,0}, {0,0,0,0}},
        {{0,0,1,0}, {0,1,1,0}, {0,1,0,0}, {0,0,0,0}},
        {{0,0,0,0}, {1,1,0,0}, {0,1,1,0}, {0,0,0,0}},
        {{0,1,0,0}, {1,1,0,0}, {1,0,0,0}, {0,0,0,0}}
    },
    // 5: J
    {
        {{1,0,0,0}, {1,1,1,0}, {0,0,0,0}, {0,0,0,0}},
        {{0,1,1,0}, {0,1,0,0}, {0,1,0,0}, {0,0,0,0}},
        {{0,0,0,0}, {1,1,1,0}, {0,0,1,0}, {0,0,0,0}},
        {{0,1,0,0}, {0,1,0,0}, {1,1,0,0}, {0,0,0,0}}
    },
    // 6: L
    {
        {{0,0,1,0}, {1,1,1,0}, {0,0,0,0}, {0,0,0,0}},
        {{0,1,0,0}, {0,1,0,0}, {0,1,1,0}, {0,0,0,0}},
        {{0,0,0,0}, {1,1,1,0}, {1,0,0,0}, {0,0,0,0}},
        {{1,1,0,0}, {0,1,0,0}, {0,1,0,0}, {0,0,0,0}}
    }
};

// Funkcja pomocnicza dla UI (Osoba 2) do rysowania bieżącego i następnego klocka
int gameGetPieceCell(int pieceType, int rotation, int row, int col) {
    if (pieceType < 0 || pieceType >= NUM_PIECES) return 0;
    if (rotation < 0 || rotation >= 4) return 0;
    if (row < 0 || row >= PIECE_SIZE || col < 0 || col >= PIECE_SIZE) return 0;

    return SHAPES[pieceType][rotation][row][col];
}

// Zwraca 1 w przypadku kolizji ze ścianą, dnem lub innym klockiem; 0 jeśli ruch jest legalny
int gameCheckCollision(const gameState *state, int piece, int rotation, int x, int y) {
    for (int r = 0; r < PIECE_SIZE; r++) {
        for (int c = 0; c < PIECE_SIZE; c++) {
            if (SHAPES[piece][rotation][r][c] == 0) {
                continue;
            }

            int boardX = x + c;
            int boardY = y + r;

            // Kolizja z bokami lub dnem planszy
            if (boardX < 0 || boardX >= BOARD_COLS || boardY >= BOARD_ROWS) {
                return 1;
            }

            // Kolizja z już ułożonym klockiem (sprawdzamy tylko w obrębie widocznej planszy)
            if (boardY >= 0 && state->board[boardY][boardX] != 0) {
                return 1;
            }
        }
    }
    return 0;
}

// Losuje kolejny klocek i ustawia go na górze planszy
void gameSpawnPiece(gameState *state) {
    state->currentPiece = state->nextPiece;
    state->nextPiece = rand() % NUM_PIECES;
    state->currentRotation = 0;
    state->currentX = (BOARD_COLS / 2) - 2;
    state->currentY = 0;

    // Brak miejsca na nowy klocek = koniec gry
    if (gameCheckCollision(state, state->currentPiece, state->currentRotation,
                           state->currentX, state->currentY)) {
        state->isGameOver = 1;
    }
}

// Inicjalizuje nowy stan gry (srand() jest wywoływane raz na starcie w main.c)
void gameInit(gameState *state) {
    memset(state->board, 0, sizeof(state->board));

    state->score = 0;
    state->level = 1;
    state->linesCleared = 0;
    state->elapsedSeconds = 0;
    state->isPaused = 0;
    state->isGameOver = 0;

    state->nextPiece = rand() % NUM_PIECES;
    gameSpawnPiece(state);
}

// Utrwala bieżący klocek na planszy (wartości 1..7 odpowiadają typom/kolorom klocków)
void gameLockPiece(gameState *state) {
    for (int r = 0; r < PIECE_SIZE; r++) {
        for (int c = 0; c < PIECE_SIZE; c++) {
            if (SHAPES[state->currentPiece][state->currentRotation][r][c] == 0) {
                continue;
            }

            int boardX = state->currentX + c;
            int boardY = state->currentY + r;

            if (boardY < 0) {
                state->isGameOver = 1;
                return;
            }

            if (boardX >= 0 && boardX < BOARD_COLS && boardY < BOARD_ROWS) {
                state->board[boardY][boardX] = state->currentPiece + 1;
            }
        }
    }
}

// Wykrywa i usuwa pełne linie, aktualizuje punkty oraz poziom trudności
int gameClearLines(gameState *state) {
    int clearedThisTurn = 0;

    for (int r = BOARD_ROWS - 1; r >= 0; r--) {
        int isFull = 1;
        for (int c = 0; c < BOARD_COLS; c++) {
            if (state->board[r][c] == 0) {
                isFull = 0;
                break;
            }
        }

        if (isFull) {
            clearedThisTurn++;

            // Przesuń wszystkie wiersze powyżej o jeden w dół
            for (int moveRow = r; moveRow > 0; moveRow--) {
                for (int c = 0; c < BOARD_COLS; c++) {
                    state->board[moveRow][c] = state->board[moveRow - 1][c];
                }
            }

            // Wyzeruj górny wiersz
            for (int c = 0; c < BOARD_COLS; c++) {
                state->board[0][c] = 0;
            }

            // Sprawdź ten sam indeks jeszcze raz, bo spadł tu nowy wiersz
            r++;
        }
    }

    if (clearedThisTurn > 0) {
        static const int linePoints[5] = {0, 100, 300, 500, 800};
        int clamped = (clearedThisTurn > 4) ? 4 : clearedThisTurn;

        state->score += linePoints[clamped] * state->level;
        state->linesCleared += clearedThisTurn;
        state->level = (state->linesCleared / 10) + 1;
    }

    return clearedThisTurn;
}

// Ruch w lewo
int gameMoveLeft(gameState *state) {
    if (state->isPaused || state->isGameOver) return 0;

    if (!gameCheckCollision(state, state->currentPiece, state->currentRotation,
                            state->currentX - 1, state->currentY)) {
        state->currentX--;
        return 1;
    }
    return 0;
}

// Ruch w prawo
int gameMoveRight(gameState *state) {
    if (state->isPaused || state->isGameOver) return 0;

    if (!gameCheckCollision(state, state->currentPiece, state->currentRotation,
                            state->currentX + 1, state->currentY)) {
        state->currentX++;
        return 1;
    }
    return 0;
}

// Obrót w prawo z prostym odbiciem od ściany (Wall Kick)
int gameRotate(gameState *state) {
    if (state->isPaused || state->isGameOver) return 0;

    int nextRotation = (state->currentRotation + 1) % 4;
    static const int kickOffsets[5] = {0, -1, 1, -2, 2};

    for (int i = 0; i < 5; i++) {
        int testX = state->currentX + kickOffsets[i];
        if (!gameCheckCollision(state, state->currentPiece, nextRotation,
                                testX, state->currentY)) {
            state->currentRotation = nextRotation;
            state->currentX = testX;
            return 1;
        }
    }
    return 0;
}

// Jeden krok grawitacji w dół (zwraca 1 jeśli opadł, 0 jeśli został zablokowany)
int gameStepDown(gameState *state) {
    if (state->isPaused || state->isGameOver) return 0;

    if (!gameCheckCollision(state, state->currentPiece, state->currentRotation,
                            state->currentX, state->currentY + 1)) {
        state->currentY++;
        return 1;
    }

    gameLockPiece(state);
    if (!state->isGameOver) {
        gameClearLines(state);
        gameSpawnPiece(state);
    }
    return 0;
}

// Ręczne przyspieszenie opadania (+1 pkt za każdy wiersz)
void gameSoftDrop(gameState *state) {
    if (gameStepDown(state)) {
        state->score += 1;
    }
}

// Natychmiastowy zrzut na samo dno (+2 pkt za każdy wiersz)
void gameHardDrop(gameState *state) {
    if (state->isPaused || state->isGameOver) return;

    int droppedRows = 0;
    while (!gameCheckCollision(state, state->currentPiece, state->currentRotation,
                               state->currentX, state->currentY + 1)) {
        state->currentY++;
        droppedRows++;
    }

    state->score += droppedRows * 2;
    gameLockPiece(state);
    if (!state->isGameOver) {
        gameClearLines(state);
        gameSpawnPiece(state);
    }
}

// Zwraca czas (w ms) między kolejnymi krokami grawitacji dla Osoby 3
int gameGetDropIntervalMs(int level) {
    int interval = 800 - (level - 1) * 70;
    return (interval < 100) ? 100 : interval;
}