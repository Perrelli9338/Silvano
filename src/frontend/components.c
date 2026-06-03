#include "components.h"
#include <string.h>
#include "utils/colors.h"

Node* new_node(NodeType type, int pos_column, int pos_row, int width, int height, int color_pair, const char* label) {
    Node* node = malloc(sizeof(Node));
    node->type = type;
    node->pos_column = pos_column;
    node->pos_row = pos_row;
    node->width = width;
    node->height = height;
    node->color_pair = color_pair;
    node->is_focusable = 0;
    node->is_focused = 0;
    node->is_hoverable = 0;
    node->is_hovered = 0;
    node->parent = nullptr;
    node->capacity = 1;
    node->counter = 0;
    node->children = (Node**)malloc(sizeof(Node*));

    if (label != NULL) {
        node->label = strdup(label);
    } else {
        node->label = nullptr;
    }
    return node;
}

void append_child(Node* parent, Node* child) {
    if (parent->counter >= parent->capacity) {
        parent->capacity *= 2;
        Node** temp = realloc(parent->child, parent->capacity * sizeof(Node*));
        parent->child = temp;
        Node** temp = realloc(parent->children, parent->capacity * sizeof(Node*));
        parent->children = temp;
    }
    parent->children[parent->counter++] = child;
    child->parent = parent;
}

void draw_node(WINDOW* win, Node* node, int offset_x, int offset_y) {
    if (node == NULL) return;

    int abs_x = offset_x + node->pos_column;
    int abs_y = offset_y + node->pos_row;

    int active_color = node->color_pair;
    if (node->is_focused) {
        active_color = PALETTE_HOVER_TEXT;
    }
    wattron(win, COLOR_PAIR(active_color));

    switch (node->type) {
        case UI_BUTTON:
        case UI_TEXT:
            const char* pattern = node->type == UI_BUTTON ? "[ %s ]" : "%s";
            if (node->label != NULL) {
                mvwprintw(win, abs_y, abs_x, pattern, node->label);
            }
            break;
        case UI_CONTAINER:
            box(win, 0, 0);
            break;
        default: ;
    }

    wattroff(win, COLOR_PAIR(node->color_pair));

    for (int i = 0; i < node->counter; i++) {
        draw_node(win, node->children[i], offset_x, offset_y);
    }
}

void free_node(Node* node) {
    if (node == NULL) return;

    for (int i = 0; i < node->counter; i++) {
        free_node(node->children[i]);
    }

    free(node->children);
    free(node);
}
