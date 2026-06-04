#include "components.h"
#include <string.h>
#include "utils/colors.h"

Component* new_node(ComponentType type, int col, int row, int width, int height, int color_pair, const char* label) {
    Component* component = malloc(sizeof(Component));
    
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
            (Component**)malloc(sizeof(Component*)),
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
        case UI_CONTAINER:
            box(win, 0, 0);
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
