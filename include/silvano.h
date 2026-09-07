#ifndef SILVANO_SILVANO_H
#define SILVANO_SILVANO_H

typedef struct SilvanoScene SilvanoScene;

/**
* Runs the main rendering loop of Silvano
* @param exit_condition A function pointer to a callback function. 0 to exit from loop. 1 to stay.
* @param scene A function pointer pointer representing the current state of the UI
*/
void silvano_run(SilvanoScene* (*scene)(), _Bool (*exit_condition)());

#include "components.h"
#endif //SILVANO_SILVANO_H
