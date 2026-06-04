#ifndef ZPPISKY_PANIC_H
#define ZPPISKY_PANIC_H

/**
 * Chiude l'applicazione rilasciando un messaggio di errore personalizzabile
 * @param message Messaggio di errore da mostrare all'utente
 */
void panic(const char* message);

#endif //ZPPISKY_PANIC_H
