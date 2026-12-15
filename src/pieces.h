#ifndef PIECES_H
#define PIECES_H

#include "types.h"

#define CELL_SIZE 32
#define GAME_SPACE_WIDTH (CELL_SIZE * BOARD_COLS)
#define GAME_SPACE_HEIGHT (CELL_SIZE * BOARD_ROWS)
#define MARGIN 30
#define RIGHT_HUB 240
#define WINDOW_WIDTH 640
#define WINDOW_HEIGHT 700

typedef enum {
    COLOR_GRID_BG = 0,
    COLOR_BLUE    = 1,
    COLOR_CYAN    = 2,
    COLOR_GREEN   = 3,
    COLOR_PINK    = 4,
    COLOR_PURPLE  = 5,
    COLOR_RED     = 6,
    COLOR_YELLOW  = 7
} pieceColorId;

#endif
