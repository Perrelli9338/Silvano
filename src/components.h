#ifndef SILVANO_COMPONENTS_H
#define SILVANO_COMPONENTS_H
#define MAX 256
#include <curses.h>
#include <stdlib.h>
#include "utils/input.h"


// Node that makes up the tree interface
typedef struct {
    struct Component* parent;
    struct Component** children;
    int capacity;
    int counter;
} Node;

// Component position and size
typedef struct {
    int col;
    int row;
    int width;
    int height;
} Bounds;

// Properties of an input component
typedef struct {
    char input_buffer[MAX];
    int cursor_pos;
} InputData;

// Supported component types
typedef enum {
    UI_CONTAINER,
    UI_TEXT,
    UI_BUTTON,
    UI_INPUT,
    UI_ALERT,
} ComponentType;

// States of a component
typedef enum {
    FOCUSABLE,
    FOCUSED,
    HOVERABLE,
    HOVERED
} ComponentState;

// Structure of the element that makes up the scene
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
 * Initialise ncurses subsystem
 */
void init_SILVANO();

/**
 * Shutdown ncurses subsystem.
 */
void exit_SILVANO();

/**
 * Creates and initialises a new UI node
 *
 * @param type The type of the element
 * @param col Column position in the terminal
 * @param row Row position in the terminal
 * @param width Width in the terminal (per column)
 * @param height Height in the terminal (per row)
 * @param color_pair Colour palette
 * @param label Text to display
 * @return A Node struct with the relevant fields initialised
 */
Component* new_node(ComponentType type, int col, int row, int width, int height, int color_pair, const char* label);

/**
 * Adds a child node within the parent node
 * @param parent The parent node preceding the child node
 * @param child The child node following the parent node
 */
void append_child(Component* parent, Component* child);

/**
 * Displays the node and all its children in the terminal
 * @param win The ncurses window in the scene
 * @param component The nodes in the scene window
 */
void draw_node(WINDOW* win, Component* component);

/**
 * Returns the component intersected by the mouse
 * @param node The root node
 * @param mouse_x The column of the terminal where the mouse is positioned
 * @param mouse_y The row of the terminal where the mouse is positioned
 * @param parent_x The column position of the parent component
 * @param parent_y The row position of the parent component
 * @return The intersected component, or NULL otherwise
 */
Component* get_component_at(Component* node, int mouse_x, int mouse_y, int parent_x, int parent_y);

/**
 * Automatically manages navigation (hover and focus) between an array of components
 * @param focusables
 * @param count
 * @param current_focus
 * @param hovered_index
 * @param event
 * @param offset_x
 * @param offset_y
 * @return Returns true if the user has triggered an action (Click or Enter) on the element currently in focus
 */
int handle_navigation(Component** focusables, int count, int* current_focus, int* hovered_index, InputEvent event, int offset_x, int offset_y);

/**
 * Runs the visual loop for a standard menu. Automatically handles alerts if provided.
 * @return The index of the element that has been confirmed (click/Enter).
 */
int process_menu(WINDOW* win, Component* root, Component** focusables, int count, int offset_x, int offset_y, Component* alert_box);

/**
 * Deallocates the memory occupied by the element
 * @param node The node to be removed from the scene
 */
void free_node(Component* node);

#endif //SILVANO_COMPONENTS_H
