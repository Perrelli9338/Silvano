#include <ctype.h>
#include "../../include/utils/input.h"

InputEvent handle_input(WINDOW* win) {
    InputEvent event = { .type = EVENT_NONE, .raw_key = 0, .mouse_x = 0, .mouse_y = 0 };

    int ch = wgetch(win);

    if (ch == ERR) {
        return event;
    }

    event.raw_key = ch;

    switch (ch) {
        case 9:
        case KEY_RIGHT:
        case KEY_DOWN:
            event.type = EVENT_NEXT;
            break;

        case KEY_LEFT:
        case KEY_UP:
        case KEY_BTAB:
            event.type = EVENT_PREV;
            break;
        case '\n':
        case '\r':
        case KEY_ENTER:
            event.type = EVENT_ACTION;
            break;

        case KEY_BACKSPACE:
        case 127:
        case '\b':
            event.type = EVENT_DELETE;
            break;

        case KEY_MOUSE:
            MEVENT mouse_event;

            if (nc_getmouse(&mouse_event) == OK) {
                event.mouse_x = mouse_event.x;
                event.mouse_y = mouse_event.y;

                event.type = EVENT_MOUSE_MOVE;

                if (mouse_event.bstate & BUTTON4_PRESSED) {
                    event.type = EVENT_PREV;
                } else if (mouse_event.bstate & BUTTON5_PRESSED) {
                    event.type = EVENT_NEXT;
                } else if (mouse_event.bstate & (BUTTON1_PRESSED | BUTTON1_CLICKED)) {
                    event.type = EVENT_MOUSE_CLICK;
                }
            }
            break;

        default:
            if (isascii(ch) && isprint(ch)) {
                event.type = EVENT_INPUT;
            }
            break;
    }

    return event;
}
