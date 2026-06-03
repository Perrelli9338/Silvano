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
    int pos_column;
    int pos_row;
    int width;
    int height;
    int color_pair;
    char* label;

    int is_focusable;
    int is_focused;
    int is_hoverable;
    int is_hovered;

    struct Node* parent;
    struct Node** children;
    int capacity;
    int counter;
} Node;

/**
 * Crea e inizializza un nuovo nodo della UI
 *
 * @param type Il tipo dell'elemento
 * @param pos_column Posizione relativa alla colonna nel terminale
 * @param pos_row Posizione relativa alla riga nel terminale
 * @param width Larghezza che occuperà per colonna nel terminale
 * @param height Altezza che occuperà per riga nel terminale
 * @param color_pair Palette dei colori
 * @param label Testo da visuallizzare
 * @return Uno struct Node con i relativi campi iniziallizati
 */
Node* new_node(NodeType type, int pos_column, int pos_row, int width, int height, int color_pair, const char* label);

/**
 * Aggiunge un nodo figlio all'interno del nodo padre
 * @param parent Nodo padre antecedente a nodo figlio
 * @param child Nodo figlio successivo al nodo padre
 */
void append_child(Node* parent, Node* child);

/**
 * Mostra a terminale il nodo e tutti i figli che ne fanno parte
 * @param win Finestra di ncurses nella scena
 * @param node I nodi nella finestra della scena
 * @param offset_x Posizione colonna dei nodi nella finestra
 * @param offset_y Posizione riga dei nodi nella finestra
 */
void draw_node(WINDOW* win, Node* node, int offset_x, int offset_y);

/**
 * Dealloca la memoria occupata dal elemento
 * @param node Nodo da eliminare dalla scena
 */
void free_node(Node* node);

#endif //ZPPISKY_COMPONENTS_H
