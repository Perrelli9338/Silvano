#ifndef ZPPISKY_WINDOW_H
#define ZPPISKY_WINDOW_H
#include "curses.h"

/**
 * Ritorna la finestra principale
 *
 * @param height Numero delle righe del terminale da disegnare
 * @param width  Numero delle colonne del terminale da disegnare
 * @param startX Posizione in base alla colonna del terminale da dove iniziare
 * @param startY Posizione in base alla riga del terminale da dove iniziare
 * @return Ritorna lo struct WINDOW inizializzato con i parametri passati
 */
WINDOW* new_window(int height, int width, int startX, int startY);

/**
 * Ripulisce il terminale e chiude la finestra
 *
 * @param win La finestra da deallocare
 */
void del_window(WINDOW* win);

#endif
