#include "types.h"
#include "input.h"
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#ifdef _WIN32
    #include <conio.h>
#else
    #include <unistd.h>
    #include <termios.h>
    #include <fcntl.h>

    // Przechowujemy oryginalne ustawienia terminala Linuxa, aby je przywrócić przy wyjściu
    static struct termios origTermios;
    static int terminalInitialized = 0;
#endif

void inputInit(void) {
#ifndef _WIN32
    if (terminalInitialized) return;

    struct termios newTermios;
    tcgetattr(STDIN_FILENO, &origTermios);
    newTermios = origTermios;

    // ICANON: wyłącza buforowanie linii (nie trzeba naciskać Enter)
    // ECHO: wyłącza automatyczne wypisywanie wciśniętych znaków w konsoli
    newTermios.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newTermios);

    // Ustawienie standardowego wejścia w tryb nieblokujący
    int flags = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, flags | O_NONBLOCK);

    terminalInitialized = 1;
#endif
}

void inputCleanup(void) {
#ifndef _WIN32
    if (!terminalInitialized) return;

    tcsetattr(STDIN_FILENO, TCSANOW, &origTermios);

    int flags = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, flags & ~O_NONBLOCK);

    terminalInitialized = 0;
#endif
}

playerAction inputGetAction(void) {
#ifdef _WIN32
    if (!_kbhit()) {
        return ACTION_NONE;
    }

    int ch = _getch();

    // Klawisze strzałek na Windows wysyłają najpierw kod 0 lub 224, a potem właściwy kod klawisza
    if (ch == 0 || ch == 224) {
        int arrow = _getch();
        switch (arrow) {
            case 75: return ACTION_MOVE_LEFT;  // Strzałka w lewo
            case 77: return ACTION_MOVE_RIGHT; // Strzałka w prawo
            case 72: return ACTION_ROTATE;     // Strzałka w górę
            case 80: return ACTION_SOFT_DROP;  // Strzałka w dół
            default: return ACTION_NONE;
        }
    }
#else
    int ch = getchar();
    if (ch == EOF) {
        return ACTION_NONE;
    }

    // Strzałki na Linuxie to 3-znakowa sekwencja ucieczki: ESC (27) -> '[' (91) -> 'A'/'B'/'C'/'D'
    if (ch == 27) {
        int next1 = getchar();
        if (next1 == EOF) {
            return ACTION_QUIT; // Gracz nacisnął samo ESC
        }
        if (next1 == '[') {
            int next2 = getchar();
            switch (next2) {
                case 'D': return ACTION_MOVE_LEFT;  // Strzałka w lewo
                case 'C': return ACTION_MOVE_RIGHT; // Strzałka w prawo
                case 'A': return ACTION_ROTATE;     // Strzałka w górę
                case 'B': return ACTION_SOFT_DROP;  // Strzałka w dół
                default:  return ACTION_NONE;
            }
        }
        return ACTION_NONE;
    }
#endif

    // Standardowe klawisze (identyczne na Windows i Linux)
    switch (tolower(ch)) {
        case 'a': return ACTION_MOVE_LEFT;
        case 'd': return ACTION_MOVE_RIGHT;
        case 'w': return ACTION_ROTATE;
        case 's': return ACTION_SOFT_DROP;
        case ' ': return ACTION_HARD_DROP;
        case 'p': return ACTION_PAUSE;
        case 'q': return ACTION_QUIT;
        case 27:  return ACTION_QUIT; // ESC na Windows
        default:  return ACTION_NONE;
    }
}

void inputReadPlayerName(char *buffer, int maxLen) {
    if (buffer == NULL || maxLen <= 1) return;

    // Na czas wpisywania nicku przywracamy normalny tryb terminala,
    // żeby gracz widział wpisywane litery i mógł użyć Backspace oraz Enter
    inputCleanup();

    // Czyszczenie bufora wejścia z klawiszy wciśniętych przypadkowo tuż przed Game Over
#ifdef _WIN32
    while (_kbhit()) {
        (void)_getch();
    }
#else
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
#endif

    if (fgets(buffer, maxLen, stdin) != NULL) {
        // Usunięcie znaku nowej linii '\n' z końca napisu
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';
        }
    }

    // Jeśli gracz wcisnął sam Enter bez wpisywania tekstu, ustawiamy domyślny nick
    if (strlen(buffer) == 0) {
        strncpy(buffer, "Anonim", maxLen - 1);
        buffer[maxLen - 1] = '\0';
    }

    // Ponowne włączenie trybu nieblokującego gry
    inputInit();
}