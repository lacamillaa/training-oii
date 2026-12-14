#include <iostream>

using namespace std;

#include "movement.h"

int main() {
    int X = 3;
    int Y = 4;
    // generazione di un nuovo paio di coordinate
    auto [X1, Y1] = move_coords(X, Y, 2, 1);
    cout << X << " " << Y << endl;      // 3 4
    cout << X1 << " " << Y1 << endl;    // 2 4
    // spostamento definitivo
    move_def(&X, &Y, 2, 2);
    cout << X << " " << Y << endl;      // 1 4
    return 0;
}
