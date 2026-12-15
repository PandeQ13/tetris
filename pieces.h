#ifndef PIECES
#define PIECES

#define CELL_SIZE = 32
#define BOARD_ROWS 20
#define BOARD_COLS 10
#define GAME_SPACE_WIDTH = CELL_SIZE*BOARD_COLS
#define GAME_SPACE_HEIGHT = CELL_SIZE*BOARD_ROWS
#define MARGIN = 30
#define RIGHT_HUB = 240
#define WINDOW_WIDTH = 640
#define WINDOW_HEIGHT = 700
#define COLOR_GRID_BG    0
#define COLOR_BLUE       1
#define COLOR_CYAN       2
#define COLOR_GREEN      3
#define COLOR_PINK       4
#define COLOR_PURPLE     5
#define COLOR_RED        6
#define COLOR_YELLOW     7

int colors[8] = 
{
    COLOR_GRID_BG,
    COLOR_BLUE,
    COLOR_CYAN,
    COLOR_GREEN,
    COLOR_PINK,
    COLOR_PURPLE,
    COLOR_RED,
    COLOR_YELLOW
};



#endif