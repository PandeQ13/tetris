#include "ui.h"
// #include "game.h"
#include <raylib.h>
#include <string.h>

#define CELL_SIZE 32
#define BOARD_OFFSET_X 30
#define BOARD_OFFSET_Y 30
#define HUD_OFFSET_X (BOARD_OFFSET_X + BOARD_COLS * CELL_SIZE + 30)

#define WINDOW_WIDTH  (HUD_OFFSET_X + 220)
#define WINDOW_HEIGHT (BOARD_OFFSET_Y * 2 + BOARD_ROWS * CELL_SIZE)

// Kolory odpowiadające wartościom w board[][] (0 = pusty, 1..7 = typy klocków 0..6 + 1)
static const Color PIECE_COLORS[8] = {
    { 30, 30, 38, 255 },    // 0: Puste pole
    { 0, 240, 240, 255 },   // 1: I (Cyan)
    { 240, 240, 0, 255 },   // 2: O (Yellow)
    { 160, 0, 240, 255 },   // 3: T (Purple)
    { 0, 240, 0, 255 },     // 4: S (Green)
    { 240, 0, 0, 255 },     // 5: Z (Red)
    { 0, 80, 240, 255 },    // 6: J (Blue)
    { 240, 160, 0, 255 }    // 7: L (Orange)
};

static void drawCell(int pixelX, int pixelY, int size, int colorIndex) {
    if (colorIndex < 0 || colorIndex > 7) colorIndex = 0;
    DrawRectangle(pixelX, pixelY, size - 1, size - 1, PIECE_COLORS[colorIndex]);
}

void uiInit(void) {
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Tetris C");
    SetTargetFPS(60);
}

void uiClose(void) {
    CloseWindow();
}

bool uiShouldClose(void) {
    return WindowShouldClose();
}

void uiDrawGame(const gameState *state) {
    BeginDrawing();
    ClearBackground((Color){ 18, 18, 24, 255 });

    // 1. Ramka planszy
    DrawRectangleLines(
        BOARD_OFFSET_X - 2,
        BOARD_OFFSET_Y - 2,
        BOARD_COLS * CELL_SIZE + 4,
        BOARD_ROWS * CELL_SIZE + 4,
        GRAY
    );

    // 2. Zablokowane klocki na planszy
    for (int r = 0; r < BOARD_ROWS; r++) {
        for (int c = 0; c < BOARD_COLS; c++) {
            int px = BOARD_OFFSET_X + c * CELL_SIZE;
            int py = BOARD_OFFSET_Y + r * CELL_SIZE;
            drawCell(px, py, CELL_SIZE, state->board[r][c]);
        }
    }

    // 3. Aktywny klocek (korzysta z gameGetPieceCell z game.h!)
    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 4; c++) {
            if (gameGetPieceCell(state->currentPiece, state->currentRotation, r, c)) {
                int bx = state->currentX + c;
                int by = state->currentY + r;
                if (by >= 0 && by < BOARD_ROWS && bx >= 0 && bx < BOARD_COLS) {
                    int px = BOARD_OFFSET_X + bx * CELL_SIZE;
                    int py = BOARD_OFFSET_Y + by * CELL_SIZE;
                    drawCell(px, py, CELL_SIZE, state->currentPiece + 1);
                }
            }
        }
    }

    // 4. Panel boczny (HUD)
    int y = BOARD_OFFSET_Y;
    DrawText("NEXT", HUD_OFFSET_X, y, 20, LIGHTGRAY);
    y += 30;

    // Podgląd następnego klocka (ramka 4x4)
    int previewCell = 24;
    DrawRectangleLines(HUD_OFFSET_X - 4, y - 4, 4 * previewCell + 8, 4 * previewCell + 8, DARKGRAY);
    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 4; c++) {
            if (gameGetPieceCell(state->nextPiece, 0, r, c)) {
                drawCell(
                    HUD_OFFSET_X + c * previewCell,
                    y + r * previewCell,
                    previewCell,
                    state->nextPiece + 1
                );
            }
        }
    }
    y += 4 * previewCell + 35;

    // Statystyki na żywo
    DrawText("SCORE", HUD_OFFSET_X, y, 20, LIGHTGRAY);
    DrawText(TextFormat("%d", state->score), HUD_OFFSET_X, y + 25, 26, WHITE);
    y += 75;

    DrawText("LEVEL", HUD_OFFSET_X, y, 20, LIGHTGRAY);
    DrawText(TextFormat("%d", state->level), HUD_OFFSET_X, y + 25, 26, SKYBLUE);
    y += 75;

    DrawText("LINES", HUD_OFFSET_X, y, 20, LIGHTGRAY);
    DrawText(TextFormat("%d", state->linesCleared), HUD_OFFSET_X, y + 25, 26, WHITE);
    y += 75;

    int mins = state->elapsedSeconds / 60;
    int secs = state->elapsedSeconds % 60;
    DrawText("TIME", HUD_OFFSET_X, y, 20, LIGHTGRAY);
    DrawText(TextFormat("%02d:%02d", mins, secs), HUD_OFFSET_X, y + 25, 26, WHITE);

    // 5. Nakładka pauzy
    if (state->isPaused) {
        DrawRectangle(BOARD_OFFSET_X, BOARD_OFFSET_Y, BOARD_COLS * CELL_SIZE, BOARD_ROWS * CELL_SIZE, (Color){ 0, 0, 0, 170 });
        DrawText("PAUZA", BOARD_OFFSET_X + 100, BOARD_OFFSET_Y + 290, 32, YELLOW);
    }

    EndDrawing();
}

void uiDrawLeaderboard(const highScoreEntry entries[], int count) {
    BeginDrawing();
    ClearBackground((Color){ 18, 18, 24, 255 });

    DrawText("TOP 10 RANKING", 180, 40, 32, GOLD);

    int startY = 110;
    DrawText("#", 50, startY, 20, GRAY);
    DrawText("NICK", 95, startY, 20, GRAY);
    DrawText("PUNKTY", 290, startY, 20, GRAY);
    DrawText("LVL", 410, startY, 20, GRAY);
    DrawText("CZAS", 480, startY, 20, GRAY);
    DrawLine(45, startY + 28, WINDOW_WIDTH - 45, startY + 28, DARKGRAY);

    int limit = 0;
    if (entries != NULL && count > 0) {
        limit = (count > MAX_HIGHSCORES) ? MAX_HIGHSCORES : count;
    }

    if (limit == 0) {
        DrawText("Brak zapisanych wynikow", 170, startY + 80, 22, LIGHTGRAY);
    } else {
        for (int i = 0; i < limit; i++) {
            int rowY = startY + 45 + i * 42;
            int mins = entries[i].playTimeSeconds / 60;
            int secs = entries[i].playTimeSeconds % 60;

            DrawText(TextFormat("%d.", i + 1), 50, rowY, 20, WHITE);
            DrawText(entries[i].playerName, 95, rowY, 20, WHITE);
            DrawText(TextFormat("%d", entries[i].score), 290, rowY, 20, SKYBLUE);
            DrawText(TextFormat("%d", entries[i].level), 410, rowY, 20, LIGHTGRAY);
            DrawText(TextFormat("%02d:%02d", mins, secs), 480, rowY, 20, LIGHTGRAY);
        }
    }

    DrawText("Nacisnij ENTER, aby wrocic", 155, WINDOW_HEIGHT - 60, 20, GREEN);
    EndDrawing();
}

bool uiDrawGameOver(int score, bool isTop10, char *nameBuffer, size_t maxLen) {
    bool submitted = false;

    if (isTop10 && nameBuffer != NULL && maxLen > 1) {
        size_t len = strlen(nameBuffer);
        int key = GetCharPressed();
        while (key > 0) {
            if (key >= 32 && key <= 125 && len < maxLen - 1) {
                nameBuffer[len] = (char)key;
                nameBuffer[len + 1] = '\0';
                len++;
            }
            key = GetCharPressed();
        }

        if (IsKeyPressed(KEY_BACKSPACE) && len > 0) {
            nameBuffer[len - 1] = '\0';
        }
    }

    if (IsKeyPressed(KEY_ENTER)) {
        if (isTop10 && nameBuffer != NULL && strlen(nameBuffer) == 0) {
            strncpy(nameBuffer, "GRACZ", maxLen - 1);
            nameBuffer[maxLen - 1] = '\0';
        }
        submitted = true;
    }

    BeginDrawing();
    ClearBackground((Color){ 18, 18, 24, 255 });

    DrawText("GAME OVER", 185, 140, 42, RED);
    DrawText(TextFormat("Twoj wynik: %d", score), 205, 210, 26, WHITE);

    if (isTop10) {
        DrawText("Nowy rekord Top 10! Wpisz nick:", 135, 290, 22, GOLD);
        DrawRectangleLines(170, 335, 260, 45, SKYBLUE);
        DrawText(TextFormat("%s_", nameBuffer ? nameBuffer : ""), 185, 347, 24, WHITE);
        DrawText("Zatwierdz klawiszem ENTER", 170, 405, 18, LIGHTGRAY);
    } else {
        DrawText("Nacisnij ENTER, aby kontynuowac", 145, 330, 20, LIGHTGRAY);
    }

    EndDrawing();
    return submitted;
}