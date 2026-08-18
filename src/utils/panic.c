#include "../../include/utils/panic.h"
#include <stdio.h>
#include <stdlib.h>

void panic(const char* message) {
    fprintf(stderr, "Memory error in %s\n", message);
    exit(EXIT_FAILURE);
}
