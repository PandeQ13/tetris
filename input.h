#ifndef INPUT_H
#define INPUT_H

#include "types.h"

// Akcje możliwe do wykonania przez gracza
typedef enum {
    ACTION_NONE = 0,
    ACTION_MOVE_LEFT,
    ACTION_MOVE_RIGHT,
    ACTION_ROTATE,
    ACTION_SOFT_DROP, // Przyspieszone opadanie w dół (strzałka w dół / S)
    ACTION_HARD_DROP, // Natychmiastowe zrzucenie klocka na dno (Spacja)
    ACTION_PAUSE,     // Pauza (P)
    ACTION_QUIT       // Wyjście z gry (Q / ESC)
} playerAction;

// Inicjalizacja trybu wejścia (na Linuxie wyłącza czekanie na Enter i wypisywanie klawiszy)
void inputInit(void);

// Przywrócenie domyślnych ustawień terminala przy zamykaniu gry
void inputCleanup(void);

// Nieblokujące pobranie akcji gracza (zwraca ACTION_NONE, jeśli żaden klawisz nie został wciśnięty)
playerAction inputGetAction(void);

// Blokujące wczytanie nicku gracza do tabeli rankingu (po zakończeniu rozgrywki)
void inputReadPlayerName(char *buffer, int maxLen);

#endif