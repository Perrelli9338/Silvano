#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "curspriv.h"
#include "silvano.h"
#include "utils/window.h"

#define MINUTES 1

static constexpr int SECONDS = MINUTES * 60;

static time_t start_time = 0;
static bool   started    = false;
static int    remaining  = 0;

static char timer_label[32];
static Component*     timer_text = nullptr;
static SilvanoScene*  eg_scene      = nullptr;
static int color = 0;

static void update_remaining(void) {
    if (!started) {
        start_time = time(NULL);
        started = true;
    }
    const time_t elapsed = time(NULL) - start_time;
    remaining = SECONDS - (int)elapsed;
    if (remaining < 0) remaining = 0;
}

static SilvanoScene* scene(void) {
    update_remaining();

    const int minutes = remaining / 60;
    const int seconds = remaining % 60;
    snprintf(timer_label, sizeof(timer_label), "%02d:%02d", minutes, seconds);

    free(timer_text->label);
    timer_text->label = strdup(timer_label);

    return eg_scene;
}

static _Bool keep_running(void) {
    update_remaining();
    return remaining > 0;
}

int main(void) {
    eg_scene = init_ui();

    const WINDOW* win = get_window(eg_scene);

    const int center_window_col = win->_maxx / 2;
    const int center_window_row = win->_maxy / 2;
    Component* container = new_node(UI_CONTAINER, center_window_col, center_window_row, 20, 5, &color, nullptr);

    const int center_container_col = container->bounds.col + (container->bounds.width / 2);
    const int center_container_row = container->bounds.row + (container->bounds.height / 2);
    timer_text = new_node(UI_TEXT, center_container_col, center_container_row, 5, 1, &color, timer_label);

    append_child(container, timer_text);
    add_component(eg_scene, container);

    silvano_run(scene, keep_running);
    return 0;
}