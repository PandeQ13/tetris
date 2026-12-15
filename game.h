#ifndef GAME_H
#define GAME_H

#include "types.h"

// Inicjalizuje planszę, statystyki oraz losuje pierwsze klocki
void gameInit(gameState state);

// Funkcje ruchu i obrotu sterowane przez gracza (zwracają 1 przy sukcesie, 0 przy kolizji)
int gameMoveLeft(gameStatestate);
int gameMoveRight(gameState state);
int gameRotate(gameStatestate);

// Opadanie klocka:
// gameStepDown: pojedynczy krok grawitacji w dół (1 = opadł, 0 = zablokowany na dole)
int gameStepDown(gameState state);
void gameSoftDrop(gameStatestate);
void gameHardDrop(gameState state);

// Zwraca interwał czasowy (w milisekundach) między kolejnymi krokami grawitacji
int gameGetDropIntervalMs(int level);

// Funkcja pomocnicza dla modułu UI (Osoba 2) do rysowania kształtów klocków (siatka 4x4)
int gameGetPieceCell(int pieceType, int rotation, int row, int col);

// Funkcje wewnętrzne logiki planszy (udostępnione na wypadek testów)
int gameCheckCollision(const gameStatestate, int piece, int rotation, int x, int y);
void gameSpawnPiece(gameState state);
void gameLockPiece(gameStatestate);
int gameClearLines(gameState *state);

#endif
