#include "../../include/utils/window.h"

typedef struct SilvanoScene {
    WINDOW* window;
    Component* root;
};

WINDOW* new_window(int height, int width, int startX, int startY) {
    WINDOW *win = newwin(height, width, startY, startX); // Initialises a new window
    keypad(win, TRUE); // Enables the keys on the window
    return win;
}

WINDOW* get_window(SilvanoScene* scene) {
    return scene->window;
}

void del_window(WINDOW* win) {
    if (win != NULL) {
        delwin(win); // Deallocates the window
    }
    // Clears the terminal
    clear();
    // Refreshes the terminal
    refresh();
}