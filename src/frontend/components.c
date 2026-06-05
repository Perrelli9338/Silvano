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

Component* get_component_at(Component* node, int mouse_x, int mouse_y, int offset_x, int offset_y) {
    if (node == NULL) return NULL;

    int abs_x = offset_x + node->bounds.col;
    int abs_y = offset_y + node->bounds.row;

    if (mouse_x < abs_x || mouse_x >= abs_x + node->bounds.width ||
        mouse_y < abs_y || mouse_y >= abs_y + node->bounds.height) {
        return NULL;
    }

    for (int i = node->node.counter - 1; i >= 0; i--) {
        Component* hit = get_component_at(node->node.children[i], mouse_x, mouse_y, offset_x, offset_y);
        if (hit != NULL) {
            return hit;
        }
    }

    return node;
}

void draw_node(WINDOW* win, Component* component, int offset_x, int offset_y) {
    if (component == NULL) return;

    int abs_x = offset_x + component->bounds.col;
    int abs_y = offset_y + component->bounds.row;

    int active_color = component->color_pair;
    if (component->state == FOCUSED || component->state == HOVERED) {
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
            int label_len = component->label ? strlen(component->label) : 0;
            int prefix_len = label_len > 0 ? label_len + 2 : 0;

            int max_text_width = component->bounds.width - prefix_len;
            if (max_text_width <= 0) break;

            int input_color = (component->state == FOCUSED) ? PALETTE_HOVER_TEXT : PALETTE_NORMAL_TEXT;
            wattron(win, input_color);

            mvwhline(win, abs_y, abs_x + prefix_len, ' ', max_text_width);

            int text_len = strlen(component->content.input.input_buffer);

            int start_idx = 0;
            if (component->content.input.cursor_pos >= max_text_width) {
                start_idx = component->content.input.cursor_pos - max_text_width + 1;
            }

            mvwaddnstr(win, abs_y, abs_x + prefix_len, component->content.input.input_buffer + start_idx, max_text_width);
            wattroff(win, COLOR_PAIR(input_color));

            wattron(win, COLOR_PAIR(PALETTE_HOVER_TEXT));
            if (start_idx > 0) {
                mvwaddch(win, abs_y, abs_x + prefix_len, '<');
            }
            if (text_len - start_idx > max_text_width) {
                mvwaddch(win, abs_y, abs_x + component->bounds.width - 1, '>');
            }
            wattroff(win, COLOR_PAIR(PALETTE_HOVER_TEXT));

            if (component->state == FOCUSED) {
                int screen_cursor_x = abs_x + prefix_len + (component->content.input.cursor_pos - start_idx);
                wmove(win, abs_y, screen_cursor_x);
            }
            break;
        case UI_CONTAINER:
            for (int r = 0; r < component->bounds.height; r++) {
                mvwhline(win, abs_y + r, abs_x, ' ', component->bounds.width);
            }
            mvwhline(win, abs_y, abs_x, 0, component->bounds.width);
            mvwhline(win, abs_y + component->bounds.height - 1, abs_x, 0, component->bounds.width);

            mvwvline(win, abs_y, abs_x, 0, component->bounds.height);
            mvwvline(win, abs_y, abs_x + component->bounds.width - 1, 0, component->bounds.height);

            mvwaddch(win, abs_y, abs_x, ACS_ULCORNER);
            mvwaddch(win, abs_y, abs_x + component->bounds.width - 1, ACS_URCORNER);
            mvwaddch(win, abs_y + component->bounds.height - 1, abs_x, ACS_LLCORNER);
            mvwaddch(win, abs_y + component->bounds.height - 1, abs_x + component->bounds.width - 1, ACS_LRCORNER);
            
            if (component->label != NULL && component->type == UI_ALERT) {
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
