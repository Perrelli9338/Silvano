#ifndef SILVANO_INPUT_H
#define SILVANO_INPUT_H
#include <curses.h>

typedef enum {
    EVENT_NONE,
    EVENT_NEXT,
    EVENT_PREV,
    EVENT_ACTION,
    EVENT_INPUT,
    EVENT_DELETE,
    EVENT_MOUSE_CLICK,
    EVENT_MOUSE_MOVE
} EventType;

typedef struct {
    EventType type;
    int raw_key;
    int mouse_x;
    int mouse_y;
} InputEvent;

/**
 * Legge gli input della finestra passata
 * @param win La finestra da cui leggere gli input
 * @return L'evento dell'input
 */
InputEvent handle_input(WINDOW* win);

#endif //SILVANO_INPUT_H
