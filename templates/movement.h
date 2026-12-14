#ifndef TEMPLATES_MOVEMENT_H
#define TEMPLATES_MOVEMENT_H

#include <utility>

std::pair<int, int> move_coords (int X, int Y, short dir, int qt);

void move_def (int* X, int* Y, short dir, int qt);

#endif //TEMPLATES_MOVEMENT_H
