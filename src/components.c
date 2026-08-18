#include <string.h>
#include "../include/components.h"
#include "utils/colors.h"
#include "utils/panic.h"
#include "../include/utils/errors.h"

// Initialise the colour palette
void config_colors() {
    start_color(); // Enable colours
    // Palette number, text and background colours
    init_pair(PALETTE_TITLE, COLORS_TITLE);
    init_pair(PALETTE_SUBTITLE, COLORS_SUBTITLE);
    init_pair(PALETTE_NORMAL_TEXT, COLORS_NORMAL_TEXT);
    init_pair(PALETTE_HOVER_TEXT, COLORS_HOVER_TEXT);
    init_pair(PALETTE_FOCUS_TEXT, COLORS_FOCUS_TEXT);
    init_pair(PALETTE_BACKGROUND, COLORS_BACKGROUND);
    init_pair(PALETTE_ALERT, COLORS_WARNING);
}

// Initialise and configure ncurses
void init_ui() {
    initscr(); // Initialises ncurses
    clear(); // Clears the terminal
    noecho(); // Disables the display of input
    cbreak(); // Disables line buffering
    curs_set(0); // Hides the cursor
    keypad(stdscr, TRUE); // Enable arrow key input
    mousemask(ALL_MOUSE_EVENTS | REPORT_MOUSE_POSITION, nullptr);
    if (has_colors()) {
        config_colors();
    }
    bkgd(COLOR_PAIR(PALETTE_BACKGROUND));
    refresh(); // Refresh the terminal
}

// Exit ncurses
void exit_ui() {
    fflush(stdout);
    // Clear the terminal
    clear();
    // Refresh the terminal
    refresh();
    // Exit ncurses
    endwin();
}

Component* new_node(ComponentType type, int col, int row, int width, int height, int color_pair, const char* label) {
    Component* component = calloc(1, sizeof(Component));
    Component** children = calloc(1, sizeof(Component*));
    if (LINES < height || COLS < width) {
        height = LINES;
        width  = COLS;
    }
    if (component == nullptr || children == nullptr) panic(ERR_NEW_NODE);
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
        label == nullptr ? nullptr : strdup(label)
    };

    return component;
}

void append_child(Component* parent, Component* child) {
    if (parent->node.counter >= parent->node.capacity) {
        parent->node.capacity *= 2;
        Component** temp = realloc(parent->node.children, parent->node.capacity * sizeof(Component*));
        if (temp == nullptr) panic(ERR_ADD_NODE );
        parent->node.children = temp;
    }
    parent->node.children[parent->node.counter++] = child;
    child->node.parent = parent;
}

Component* get_component_at(Component* node, int mouse_x, int mouse_y, int parent_x, int parent_y) {
    if (node == nullptr) return nullptr;

    int abs_x = parent_x + node->bounds.col;
    int abs_y = parent_y + node->bounds.row;

    int in_x = (mouse_x >= abs_x) & (mouse_x < abs_x + node->bounds.width);
    int in_y = (mouse_y >= abs_y) & (mouse_y < abs_y + node->bounds.height);

    if (!(in_x & in_y)) return nullptr;

    Component* current = node;

    while (1) {
        Component* next_node = nullptr;

        for (int i = current->node.counter - 1; i >= 0; i--) {
            Component* child = current->node.children[i];

            if (child == nullptr) continue;

            int child_abs_x = abs_x + child->bounds.col;
            int child_abs_y = abs_y + child->bounds.row;

            in_x = (mouse_x >= child_abs_x) & (mouse_x < child_abs_x + child->bounds.width);
            in_y = (mouse_y >= child_abs_y) & (mouse_y < child_abs_y + child->bounds.height);

            if (!(in_x & in_y)) continue;

            next_node = child;

            abs_x = child_abs_x;
            abs_y = child_abs_y;

            break;
        }

        if (next_node != nullptr) {
            current = next_node;
        } else {
            break;
        }
    }

    return current;
}

int process_menu(WINDOW* win, Component* root, Component** focusables, int count, int offset_x, int offset_y, Component* alert_box) {
    int current_focus = 0;
    int hovered_index = -1;
    int needs_redraw = 1;

    focusables[current_focus]->state = FOCUSED;

    while (true) {
        if (needs_redraw) {
            werase(win);
            draw_node(win, root);

            // If there is an alert, and it has text, it displays it and freezes the UI
            if (alert_box != nullptr) {
                draw_node(win, alert_box);
                needs_redraw = 0;
            }

            wrefresh(win);
        }

        InputEvent event = handle_input(win);

        if (event.type == EVENT_NONE) {
            if (alert_box == nullptr) needs_redraw = 0;
            continue;
        }

        // If the alert is on screen, any input (except moving the mouse) closes it
        if (alert_box != nullptr && alert_box->label != nullptr) {
            if (event.type != EVENT_MOUSE_MOVE) {
                free(alert_box->label);   // Deallocates the old string
                alert_box->label = nullptr;  // Closes the alert
                needs_redraw = 1;         // Unlocks the UI
            }
            continue;
        }

        needs_redraw = 1;

        bool do_action = handle_navigation(focusables, count, &current_focus, &hovered_index, event, offset_x, offset_y);

        if (do_action) {
            return current_focus; // Returns the index of the button that was pressed
        }
    }
}

static void draw_text(WINDOW* win, Component* component, int abs_x, int abs_y, int color) {
    const char* pattern = component->type == UI_BUTTON ? "[ %s ]" : "%s";
    if (component->label != nullptr) {
        mvwprintw(win, abs_y, abs_x, pattern, component->label);
    }
}

static void draw_input(WINDOW* win, Component* component, int abs_x, int abs_y, int active_color) {
    int label_len = component->label ? strlen(component->label) : 0;
    int prefix_len = label_len > 0 ? label_len + 2 : 0;

    int max_text_width = component->bounds.width - prefix_len;
    if (max_text_width <= 0) return;

    wattron(win, COLOR_PAIR(active_color));

    mvwhline(win, abs_y, abs_x + prefix_len, ' ', max_text_width);

    int text_len = strlen(component->content.input.input_buffer);

    int start_idx = 0;
    if (component->content.input.cursor_pos >= max_text_width) {
        start_idx = component->content.input.cursor_pos - max_text_width + 1;
    }

    mvwaddnstr(win, abs_y, abs_x + prefix_len, component->content.input.input_buffer + start_idx, max_text_width);
    wattroff(win, COLOR_PAIR(active_color));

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
}

static void draw_container(WINDOW* win, Component* component, int abs_x, int abs_y, int color) {
    for (int r = 0; r < component->bounds.height; r++) {
        mvwhline(win, abs_y + r, abs_x, ' ', component->bounds.width);
    }
    mvwhline(win, abs_y, abs_x, '-', component->bounds.width);
    mvwhline(win, abs_y + component->bounds.height - 1, abs_x, '-', component->bounds.width);

    mvwvline(win, abs_y, abs_x, 0, component->bounds.height);
    mvwvline(win, abs_y, abs_x + component->bounds.width - 1, 0, component->bounds.height);

    mvwaddch(win, abs_y, abs_x, ACS_ULCORNER);
    mvwaddch(win, abs_y, abs_x + component->bounds.width - 1, ACS_URCORNER);
    mvwaddch(win, abs_y + component->bounds.height - 1, abs_x, ACS_LLCORNER);
    mvwaddch(win, abs_y + component->bounds.height - 1, abs_x + component->bounds.width - 1, ACS_LRCORNER);

    if (component->label != nullptr && component->type == UI_ALERT) {
        int text_x = abs_x + (component->bounds.width - strlen(component->label)) / 2;
        int text_y = abs_y + (component->bounds.height / 2);
        mvwprintw(win, text_y, text_x, "%s", component->label);
    }
}

typedef void (*Components)(WINDOW*, Component*, int, int, int);

static const Components draw_components[] = {
    draw_container, // UI_CONTAINER
    draw_text,      // UI_TEXT
    draw_text,      // UI_BUTTON
    draw_input,     // UI_INPUT
    draw_container  // UI_ALERT
};

void draw_node(WINDOW* win, Component* component) {
    if (component == nullptr) return;

    int abs_x = component->bounds.col;
    int abs_y = component->bounds.row;

    int color_lookup[4] = {
        component->color_pair,
        PALETTE_FOCUS_TEXT,
        component->color_pair,
        PALETTE_HOVER_TEXT
    };

    int active_color = color_lookup[component->state];

    wattron(win, COLOR_PAIR(active_color));

    draw_components[component->type](win, component, abs_x, abs_y, active_color);

    wattroff(win, COLOR_PAIR(component->color_pair));

    // Recursively draw all children
    for (int i = 0; i < component->node.counter; i++) {
        draw_node(win, component->node.children[i]);
    }
}

int handle_navigation(Component **focusables, int count, int *current_focus, int *hovered_index, InputEvent event, int offset_x, int offset_y) {
    bool action_triggered = false;

    switch (event.type) {
        case EVENT_NEXT:
            for(int i=0; i<count; i++) focusables[i]->state = HOVERABLE;
            *current_focus = (*current_focus + 1) % count;
            focusables[*current_focus]->state = FOCUSED;
            *hovered_index = -1; // Reset the hover effect if you're navigating with the keyboard
            break;

        case EVENT_PREV:
            for(int i=0; i<count; i++) focusables[i]->state = HOVERABLE;
            *current_focus = (*current_focus - 1 + count) % count;
            focusables[*current_focus]->state = FOCUSED;
            *hovered_index = -1; // Reset the hover effect if you're navigating with the keyboard
            break;

        case EVENT_MOUSE_MOVE:
            if (*hovered_index != -1 && focusables[*hovered_index]->state == HOVERED) {
                focusables[*hovered_index]->state = HOVERABLE;
            }
            *hovered_index = -1; // Reset

            for (int i = 0; i < count; i++) {
                if (get_component_at(focusables[i], event.mouse_x, event.mouse_y, offset_x, offset_y) != nullptr) {
                    *hovered_index = i;

                    // If we aren't already writing to it, we highlight it
                    if (focusables[i]->state != FOCUSED) {
                        focusables[i]->state = HOVERED;
                    }
                    break;
                }
            }
            break;

        case EVENT_MOUSE_CLICK:
            if (*hovered_index != -1) {
                // Remove focus from the previous element
                focusables[*current_focus]->state = HOVERABLE;

                // Set the hovered element to FOCUSED
                *current_focus = *hovered_index;
                focusables[*current_focus]->state = FOCUSED;

                // If it is a button, trigger the action
                if (focusables[*current_focus]->type == UI_BUTTON) {
                    action_triggered = true;
                }
            }
            break;

        case EVENT_ACTION:
            // Pressing ENTER uses the element currently in focus
            action_triggered = true;
            break;

        default:
            break;
    }

    return action_triggered;
}

void free_node(Component* node) {
    if (node == nullptr) return;

    for (int i = 0; i < node->node.counter; i++) {
        free_node(node->node.children[i]);
    }

    if (node->label != nullptr) {
        free(node->label);
    }

    free(node->node.children);
    free(node);
}
