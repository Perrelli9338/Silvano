#ifndef SILVANO_COMPONENTS_H
#define SILVANO_COMPONENTS_H
#define MAX 256
#include <curses.h>
#include <stdlib.h>
#include "utils/input.h"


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
 * Initialize ncurses subsystem
 */
void init_SILVANO();

/**
 * Shutdown ncurses subsystem.
 */
void exit_SILVANO();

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
 */
void draw_node(WINDOW* win, Component* component);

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
 * Gestisce automaticamente la navigazione (Hover e Focus) tra un array di componenti
 * @param focusables
 * @param count
 * @param current_focus
 * @param hovered_index
 * @param event
 * @param offset_x
 * @param offset_y
 * @return Restituisce true se l'utente ha scatenato un'azione (Click o Invio) sull'elemento attualmente in focus
 */
int handle_navigation(Component** focusables, int count, int* current_focus, int* hovered_index, InputEvent event, int offset_x, int offset_y);

/**
 * Esegue il loop visivo per un menu standard. Gestisce automaticamente gli Alert se forniti.
 * @return L'indice dell'elemento che è stato confermato (Click/Invio).
 */
int process_menu(WINDOW* win, Component* root, Component** focusables, int count, int offset_x, int offset_y, Component* alert_box);

/**
 * Dealloca la memoria occupata dal elemento
 * @param node Nodo da eliminare dalla scena
 */
void free_node(Component* node);

#endif //SILVANO_COMPONENTS_H
