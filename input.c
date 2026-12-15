#include "input.h"
#include "raylib.h"
#include <string.h>

// Timery do płynnego przesuwania przy przytrzymaniu klawisza (DAS / ARR)
static float moveHoldTimer = 0.0f;
static float softDropTimer = 0.0f;

playerAction inputGetAction(float deltaTime) {
    // Klawisze systemowe / menu
    if (IsKeyPressed(KEY_ESCAPE)) return ACTION_BACK;
    if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)) return ACTION_CONFIRM;
    if (IsKeyPressed(KEY_P)) return ACTION_PAUSE;
    if (IsKeyPressed(KEY_R) || IsKeyPressed(KEY_TAB)) return ACTION_RANKING;

    // Obrót i Hard Drop (tylko pojedyncze wciśnięcie)
    if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) return ACTION_ROTATE;
    if (IsKeyPressed(KEY_SPACE)) return ACTION_HARD_DROP;

    // Ruch w lewo (pojedyncze kliknięcie lub przytrzymanie)
    if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A)) {
        moveHoldTimer = -0.15f; // Opóźnienie przed automatycznym powtarzaniem
        return ACTION_MOVE_LEFT;
    }
    if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A)) {
        moveHoldTimer += deltaTime;
        if (moveHoldTimer >= 0.06f) {
            moveHoldTimer = 0.0f;
            return ACTION_MOVE_LEFT;
        }
    }

    // Ruch w prawo (pojedyncze kliknięcie lub przytrzymanie)
    if (IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D)) {
        moveHoldTimer = -0.15f;
        return ACTION_MOVE_RIGHT;
    }
    if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) {
        moveHoldTimer += deltaTime;
        if (moveHoldTimer >= 0.06f) {
            moveHoldTimer = 0.0f;
            return ACTION_MOVE_RIGHT;
        }
    }

    // Soft Drop - przyspieszone opadanie (przytrzymanie strzałki w dół / S)
    if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) {
        softDropTimer = 0.0f;
        return ACTION_SOFT_DROP;
    }
    if (IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S)) {
        softDropTimer += deltaTime;
        if (softDropTimer >= 0.05f) {
            softDropTimer = 0.0f;
            return ACTION_SOFT_DROP;
        }
    }

    return ACTION_NONE;
}

int inputUpdateTextEntry(char *buffer, int *charCount, int maxLen) {
    if (buffer == NULL || charCount == NULL || maxLen <= 1) return 0;

    // Pobieranie znaków wpisanych z klawiatury w bieżącej klatce
    int key = GetCharPressed();
    while (key > 0) {
        // Akceptujemy drukowalne znaki ASCII (bez średnika ';', który rozdziela kolumny w pliku rankingu)
        if ((key >= 32) && (key <= 125) && (key != ';') && (*charCount < maxLen - 1)) {
            buffer[*charCount] = (char)key;
            (*charCount)++;
            buffer[*charCount] = '\0';
        }
        key = GetCharPressed();
    }

    // Obsługa Backspace
    if (IsKeyPressed(KEY_BACKSPACE) && (*charCount > 0)) {
        (*charCount)--;
        buffer[*charCount] = '\0';
    }

    // Zatwierdzenie Enterem
    if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)) {
        if (*charCount == 0) {
            strncpy(buffer, "Anonim", maxLen - 1);
            buffer[maxLen - 1] = '\0';
            *charCount = (int)strlen(buffer);
        }
        return 1;
    }

    return 0;
}
