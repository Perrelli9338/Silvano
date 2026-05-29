#ifndef ZPPISKY_COMPONENTS_H
#define ZPPISKY_COMPONENTS_H
#include <curses.h>
#include <stdlib.h>

// Tipi di nodi supportati
typedef enum {
    UI_CONTAINER,
    UI_TEXT,
    UI_BUTTON,
} NodeType;

// Struttura del elemento che compone l'interfaccia ad albero
typedef struct Node {
    NodeType type;
    int x;
    int y;
    int w;
    int h;
    int color_pair;
    char* text;

    bool is_focusable;
    bool is_focused;
    bool is_hoverable;
    bool is_hovered;

    struct Node* parent;
    struct Node** child;
    int capacity;
    int counter;
} Node;

/**
 * Crea e inizializza un nuovo nodo della UI
 *
 * @param type Il tipo dell'elemento
 * @param x Posizione relativa alla colonna nel terminale
 * @param y Posizione relativa alla riga nel terminale
 * @param w Larghezza che occuperà per colonna nel terminale
 * @param h Altezza che occuperà per riga nel terminale
 * @param color_pair Palette dei colori
 * @param text Testo da visuallizzare
 * @return Uno struct Node con i relativi campi iniziallizati
 */
Node* new_node(NodeType type, int x, int y, int w, int h, int color_pair, const char* text);

/**
 * Aggiunge un nodo figlio all'interno del nodo padre
 * @param parent
 * @param child
 */
void append_child(Node* parent, Node* child);

/**
 * Mostra a terminale il nodo e tutti i figli che ne fanno parte
 * @param win
 * @param node
 * @param offset_x
 * @param offset_y
 */
void draw_node(WINDOW* win, const Node* node, int offset_x, int offset_y);

/**
 * Dealloca la memoria occupata dal elemento
 * @param node
 */
void free_node(Node* node);

#endif //ZPPISKY_COMPONENTS_H
