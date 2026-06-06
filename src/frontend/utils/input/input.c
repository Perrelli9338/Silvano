#include "input.h"

#include <ctype.h>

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
            request_mouse_pos();
            event.mouse_x = MOUSE_X_POS;
            event.mouse_y = MOUSE_Y_POS;

            int action = BUTTON_STATUS(1) & BUTTON_ACTION_MASK;

            event.type = EVENT_MOUSE;

            if (MOUSE_WHEEL_UP) {
                event.type = EVENT_PREV;
            } else if (MOUSE_WHEEL_DOWN) {
                event.type = EVENT_NEXT;
            } else if (action == BUTTON_PRESSED || action == BUTTON_CLICKED) {
                event.type = EVENT_ACTION;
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
