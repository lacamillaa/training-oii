#include "movement.h"

std::pair<int, int> move_coords (int X, int Y, short dir, int qt) {
    int X1 = X;
    int Y1 = Y;
    switch (dir) {
        case 0:
            X1 += qt;
            break;
        case 1:
            Y1 += qt;
            break;
        case 2:
            X1 -= qt;
            break;
        case 3:
            Y1 -= qt;
            break;
        default:
            break;
    }
    return std::make_pair(X1, Y1);
}

void move_def (int* X, int* Y, short dir, int qt) {
    auto res = move_coords(*X, *Y, dir, qt);
    *X = res.first;
    *Y = res.second;
}