#include "panic.h"
#include <stdio.h>
#include <stdlib.h>

void panic(const char* message) {
    fprintf(stderr, "Errore di memoria nella %s\n", message);
    exit(EXIT_FAILURE);
}
