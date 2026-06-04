#include "components.h"
#include <string.h>
#include "utils/colors.h"
#include "utils/panic.h"
#define ERR_NEW_NODE "creazione di un nodo"
#define ERR_ADD_NODE "aggiunta di un nodo figlio"

Component* new_node(ComponentType type, int col, int row, int width, int height, int color_pair, const char* label) {
    Component* component = malloc(sizeof(Component));
    Component** children = malloc(sizeof(Component*));
    if (component == NULL || children == NULL) panic(ERR_NEW_NODE);
    *component = (Component) {
        type,
        (Bounds) {
            col,
            row,
            width,
            height
        },
        color_pair,
        type == UI_INPUT ? FOCUSABLE : HOVERABLE,
        (Node) {
            nullptr,
            children,
            1,
            0,
        },
        label == NULL ? nullptr : strdup(label)
    };

    return component;
}

void append_child(Component* parent, Component* child) {
    if (parent->node.counter >= parent->node.capacity) {
        parent->node.capacity *= 2;
        Component** temp = realloc(parent->node.children, parent->node.capacity * sizeof(Component*));
        if (temp == NULL) panic(ERR_ADD_NODE );
        parent->node.children = temp;
    }
    parent->node.children[parent->node.counter++] = child;
    child->node.parent = parent;
}

void draw_node(WINDOW* win, Component* component, int offset_x, int offset_y) {
    if (component == NULL) return;

    int abs_x = offset_x + component->bounds.col;
    int abs_y = offset_y + component->bounds.row;

    int active_color = component->color_pair;
    if (component->state == FOCUSED) {
        active_color = PALETTE_HOVER_TEXT;
    }
    wattron(win, COLOR_PAIR(active_color));

    switch (component->type) {
        case UI_BUTTON:
        case UI_TEXT:
            const char* pattern = component->type == UI_BUTTON ? "[ %s ]" : "%s";
            if (component->label != NULL) {
                mvwprintw(win, abs_y, abs_x, pattern, component->label);
            }
            break;
        case UI_INPUT:
            if (component->state == FOCUSED) {
                wattron(win, A_REVERSE);
            }

            mvwprintw(win, abs_y, abs_x, "%s: %s", component->label, component->content.input.input_buffer);

            if (component->state == FOCUSED) {
                wattroff(win, A_REVERSE);
                wmove(win, abs_y, abs_x + strlen(component->label) + 2 + component->content.input.cursor_pos);
            }
            break;
        case UI_ALERT:
            for (int r = 0; r < component->bounds.height; r++) {
                mvwhline(win, abs_y + r, abs_x, ' ', component->bounds.width);
            }
        case UI_CONTAINER:
            mvwhline(win, abs_y, abs_x, 0, component->bounds.width);
            mvwhline(win, abs_y + component->bounds.height - 1, abs_x, 0, component->bounds.width);

            mvwvline(win, abs_y, abs_x, 0, component->bounds.height);
            mvwvline(win, abs_y, abs_x + component->bounds.width - 1, 0, component->bounds.height);

            mvwaddch(win, abs_y, abs_x, ACS_ULCORNER);
            mvwaddch(win, abs_y, abs_x + component->bounds.width - 1, ACS_URCORNER);
            mvwaddch(win, abs_y + component->bounds.height - 1, abs_x, ACS_LLCORNER);
            mvwaddch(win, abs_y + component->bounds.height - 1, abs_x + component->bounds.width - 1, ACS_LRCORNER);
            
            if (component->label != NULL) {
                int text_x = abs_x + (component->bounds.width - strlen(component->label)) / 2;
                int text_y = abs_y + (component->bounds.height / 2);
                mvwprintw(win, text_y, text_x, "%s", component->label);
            }
            break;
        default: ;
    }

    wattroff(win, COLOR_PAIR(component->color_pair));

    for (int i = 0; i < component->node.counter; i++) {
        draw_node(win, component->node.children[i], offset_x, offset_y);
    }
}

void free_node(Component* node) {
    if (node == NULL) return;

    for (int i = 0; i < node->node.counter; i++) {
        free_node(node->node.children[i]);
    }

    free(node->node.children);
    free(node);
}
