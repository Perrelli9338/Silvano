#ifndef SILVANO_WINDOW_H
#define SILVANO_WINDOW_H
#include "curses.h"
#include "silvano.h"

/**
 * Returns the main window
 *
 * @param height Number of terminal rows to draw
 * @param width  Number of terminal columns to draw
 * @param startX Column position in the terminal from which to start
 * @param startY Starting position based on the terminal row
 * @return Returns the WINDOW struct initialised with the passed parameters
 */
WINDOW* new_window(int height, int width, int startX, int startY);

/**
 * Return the scene window
 *
 * @param scene The scene which get window
 * @return Returns the WINDOW struct of scene
 */
WINDOW* get_window(SilvanoScene* scene);

/**
 * Clears the terminal and closes the window
 *
 * @param win The window to be closed
 */
void del_window(WINDOW* win);

#endif
