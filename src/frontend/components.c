#include "components.h"
#include <string.h>

#include "utils/colors.h"

Node* new_node(NodeType type, int x, int y, int w, int h, int color_pair, const char* text) {
    Node* node = malloc(sizeof(Node));
    node->type = type;
    node->x = x;
    node->y = y;
    node->w = w;
    node->h = h;
    node->color_pair = color_pair;
    node->is_focusable = false;
    node->is_focused = false;
    node->is_hoverable = false;
    node->is_hovered = false;
    node->parent = nullptr;
    node->capacity = 1;
    node->counter = 0;
    node->child = (Node**)malloc(node->capacity * sizeof(Node*));

    if (text != NULL) {
        node->text = strdup(text);
    } else {
        node->text = nullptr;
    }
    return node;
}

void append_child(Node* parent, Node* child) {
    if (parent->counter >= parent->capacity) {
        parent->capacity *= 2;
        Node** temp = realloc(parent->child, parent->capacity * sizeof(Node*));
        parent->child = temp;
    }
    parent->child[parent->counter++] = child;
    child->parent = parent;
}

void draw_node(WINDOW* win, const Node* node, int offset_x, int offset_y) {
    if (node == NULL) return;

    int abs_x = offset_x + node->x;
    int abs_y = offset_y + node->y;

    int active_color = node->color_pair;
    if (node->is_focused) {
        active_color = PALETTE_HOVER_TEXT;
    }
    wattron(win, COLOR_PAIR(active_color));

    switch (node->type) {
        case UI_BUTTON:
        case UI_TEXT:
            const char* pattern = node->type == UI_BUTTON ? "[ %s ]" : "%s";
            if (node->text != NULL) {
                mvwprintw(win, abs_y, abs_x, pattern, node->text);
            }
            break;
        case UI_CONTAINER:
            box(win, 0, 0);
            break;
        default: ;
    }

    wattroff(win, COLOR_PAIR(node->color_pair));

    for (int i = 0; i < node->counter; i++) {
        draw_node(win, node->child[i], offset_x, offset_y);
    }
}

void free_node(Node* node) {
    if (node == NULL) return;

    for (int i = 0; i < node->counter; i++) {
        free_node(node->child[i]);
    }

    free(node->child);
    free(node);
}
