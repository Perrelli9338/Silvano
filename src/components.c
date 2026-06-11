#include "frontend/components.h"
#include <string.h>
#include "utils/colors.h"
#include "utils/panic.h"

#define ERR_NEW_NODE "creazione di un nodo"
#define ERR_ADD_NODE "aggiunta di un nodo figlio"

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
int init_ui() {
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
    Component* component = malloc(sizeof(Component));
    Component** children = malloc(sizeof(Component*));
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

    if (mouse_x < abs_x || mouse_x >= abs_x + node->bounds.width ||
        mouse_y < abs_y || mouse_y >= abs_y + node->bounds.height) {
        return nullptr;
        }

    for (int i = node->node.counter - 1; i >= 0; i--) {
        Component* hit = get_component_at(node->node.children[i], mouse_x, mouse_y, abs_x, abs_y);
        if (hit != nullptr) {
            return hit;
        }
    }

    return node;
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

            // Se c'è un alert ed ha un testo, lo disegna e blocca la UI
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

        // Se l'alert è a schermo, qualsiasi input (tranne muovere il mouse) lo chiude
        if (alert_box != nullptr && alert_box->label != nullptr) {
            if (event.type != EVENT_MOUSE_MOVE) {
                free(alert_box->label);   // Dealloca la vecchia stringa
                alert_box->label = nullptr;  // Spegne l'alert
                needs_redraw = 1;         // Sblocca la UI
            }
            continue;
        }

        needs_redraw = 1;

        bool do_action = handle_navigation(focusables, count, &current_focus, &hovered_index, event, offset_x, offset_y);

        if (do_action) {
            return current_focus; // Restituisce l'indice del pulsante premuto!
        }
    }
}

static void draw_text(WINDOW* win, Component* component, int abs_x, int abs_y) {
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

static void draw_container(WINDOW* win, Component* component, int abs_x, int abs_y) {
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

void draw_node(WINDOW* win, Component* component) {
    if (component == nullptr) return;

    int abs_x = component->bounds.col;
    int abs_y = component->bounds.row;

    int active_color = component->color_pair;
    if (component->state == FOCUSED || component->state == HOVERED) {
        active_color = component->state == FOCUSED ? PALETTE_FOCUS_TEXT : PALETTE_HOVER_TEXT;
    }

    wattron(win, COLOR_PAIR(active_color));

    switch (component->type) {
        case UI_BUTTON:
        case UI_TEXT:
            draw_text(win, component, abs_x, abs_y);
            break;

        case UI_INPUT:
            draw_input(win, component, abs_x, abs_y, active_color);
            break;

        case UI_ALERT:
        case UI_CONTAINER:
            draw_container(win, component, abs_x, abs_y);
            break;

        default:
            break;
    }

    wattroff(win, COLOR_PAIR(component->color_pair));

    // Disegna ricorsivamente tutti i figli
    for (int i = 0; i < component->node.counter; i++) {
        draw_node(win, component->node.children[i]);
    }
}

bool handle_navigation(Component** focusables, int count, int* current_focus, int* hovered_index, InputEvent event, int offset_x, int offset_y) {
    bool action_triggered = false;

    switch (event.type) {
        case EVENT_NEXT:
            for(int i=0; i<count; i++) focusables[i]->state = HOVERABLE;
            *current_focus = (*current_focus + 1) % count;
            focusables[*current_focus]->state = FOCUSED;
            *hovered_index = -1; // Resetta l'hover se navighi con la tastiera
            break;

        case EVENT_PREV:
            for(int i=0; i<count; i++) focusables[i]->state = HOVERABLE;
            *current_focus = (*current_focus - 1 + count) % count;
            focusables[*current_focus]->state = FOCUSED;
            *hovered_index = -1; // Resetta l'hover se navighi con la tastiera
            break;

        case EVENT_MOUSE_MOVE:
            // 1. Ripulisci visivamente il vecchio elemento hovered
            if (*hovered_index != -1 && focusables[*hovered_index]->state == HOVERED) {
                focusables[*hovered_index]->state = HOVERABLE;
            }
            *hovered_index = -1; // Reset

            // 2. Trova il nuovo elemento e salva l'indice in memoria!
            for (int i = 0; i < count; i++) {
                if (get_component_at(focusables[i], event.mouse_x, event.mouse_y, offset_x, offset_y) != nullptr) {
                    *hovered_index = i; // SALVIAMO L'INDICE!

                    // Se non ci stiamo già scrivendo dentro, lo evidenziamo
                    if (focusables[i]->state != FOCUSED) {
                        focusables[i]->state = HOVERED;
                    }
                    break;
                }
            }
            break;

        case EVENT_MOUSE_CLICK:
            // Sfruttiamo l'indice salvato in EVENT_MOUSE_MOVE! Senza ricalcolare collisioni!
            if (*hovered_index != -1) {
                // Togli il focus all'elemento precedente
                focusables[*current_focus]->state = HOVERABLE;

                // Promuovi l'elemento hovered a FOCUSED
                *current_focus = *hovered_index;
                focusables[*current_focus]->state = FOCUSED;

                // Se è un bottone, innesca l'azione
                if (focusables[*current_focus]->type == UI_BUTTON) {
                    action_triggered = true;
                }
            }
            break;

        case EVENT_ACTION:
            // La pressione di INVIO usa l'elemento attualmente in focus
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
        free(node->label);
        free_node(node->node.children[i]);
    }

    free(node->node.children);
    free(node);
}
