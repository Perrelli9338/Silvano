#include "../window/window.h"

WINDOW* new_window(int height, int width, int startX, int startY) {
    WINDOW *win = newwin(height, width, startY, startX); // Inizializza una nuova finestra
    keypad(win, TRUE); // Abilita i tasti sulla finestra
    return win;
}

void del_window(WINDOW* win) {
    if (win != NULL) {
        delwin(win); // Dealloca la finestra
    }
    // pulisce il terminale
    clear();
    // aggiorna il terminale
    refresh();
}