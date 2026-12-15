#ifndef UI_H
#define UI_H

#include "types.h"
#include <stdbool.h>
#include <stddef.h>

void uiInit(void);
void uiClose(void);
bool uiShouldClose(void);

// Rysuje planszę 10x20, aktywny klocek oraz panel boczny HUD
void uiDrawGame(const gameState *state);

// Rysuje tabelę rankingu Top 10
void uiDrawLeaderboard(const highScoreEntry entries[], int count);

// Obsługuje ekran Game Over i wpisywanie nicku (zwraca true po wciśnięciu ENTER)
bool uiDrawGameOver(int score, bool isTop10, char *nameBuffer, size_t maxLen);

#endif