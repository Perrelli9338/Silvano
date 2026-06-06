#ifndef ZPPISKY_COMPONENTS_H
#define ZPPISKY_COMPONENTS_H
#define MAX 256
#include <curses.h>
#include <stdlib.h>


// Nodo che compone l'interfaccia ad albero
typedef struct {
    struct Component* parent;
    struct Component** children;
    int capacity;
    int counter;
} Node;

// Posizione e grandezza del componente
typedef struct {
    int col;
    int row;
    int width;
    int height;
} Bounds;

// Proprietà di un componente input
typedef struct {
    char input_buffer[MAX];
    int cursor_pos;
} InputData;

// Tipi di nodi supportati
typedef enum {
    UI_CONTAINER,
    UI_TEXT,
    UI_BUTTON,
    UI_INPUT,
    UI_ALERT,
} ComponentType;

// Stati di un componente
typedef enum {
    FOCUSABLE,
    FOCUSED,
    HOVERABLE,
    HOVERED
} ComponentState;

// Struttura del elemento che compone la scena
typedef struct Component {
    ComponentType type;
    Bounds bounds;

    int color_pair;

    ComponentState state;

    Node node;


    char* label;
    union {
        InputData input;
    } content;
} Component;

/**
 * Crea e inizializza un nuovo nodo della UI
 *
 * @param type Il tipo dell'elemento
 * @param col Posizione relativa alla colonna nel terminale
 * @param row Posizione relativa alla riga nel terminale
 * @param width Larghezza che occuperà per colonna nel terminale
 * @param height Altezza che occuperà per riga nel terminale
 * @param color_pair Palette dei colori
 * @param label Testo da visuallizzare
 * @return Uno struct Node con i relativi campi inizializzati
 */
Component* new_node(ComponentType type, int col, int row, int width, int height, int color_pair, const char* label);

/**
 * Aggiunge un nodo figlio all'interno del nodo padre
 * @param parent Nodo padre antecedente a nodo figlio
 * @param child Nodo figlio successivo al nodo padre
 */
void append_child(Component* parent, Component* child);

/**
 * Mostra a terminale il nodo e tutti i figli che ne fanno parte
 * @param win Finestra di ncurses nella scena
 * @param component I nodi nella finestra della scena
 * @param parent_x Posizione colonna del nodo padre nella finestra
 * @param parent_y Posizione riga del nodo padre nella finestra
 */
void draw_node(WINDOW* win, Component* component, int parent_x, int parent_y);

/**
 * Restituisce l'elemento intersecato dal mouse
 * @param node Il nodo root
 * @param mouse_x Colonna del terminale posizione del mouse
 * @param mouse_y Riga del terminale posizione del mouse
 * @param parent_x Posizione colonna del componente padre
 * @param parent_y Posizione riga del componente padre
 * @return Il componente intersecato o in caso contrario NULL
 */
Component* get_component_at(Component* node, int mouse_x, int mouse_y, int parent_x, int parent_y);

/**
 * Dealloca la memoria occupata dal elemento
 * @param node Nodo da eliminare dalla scena
 */
void free_node(Component* node);

#endif //ZPPISKY_COMPONENTS_H
