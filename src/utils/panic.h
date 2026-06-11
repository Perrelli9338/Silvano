#ifndef SILVANO_PANIC_H
#define SILVANO_PANIC_H

/**
 * Chiude l'applicazione rilasciando un messaggio di errore personalizzabile
 * @param message Messaggio di errore da mostrare all'utente
 */
void panic(const char* message);

#endif //SILVANO_PANIC_H
