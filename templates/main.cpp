#include <iostream>

#include "dijkstra.h"

using namespace std;

int main() {
    auto E = vector<pair<int, int>>({
        {0, 1}, {0, 2}, {0, 3}, {0, 4},
        {1, 4}, {3, 4}
    });
    auto D = vector<unsigned long long>({4, 2, 2, 9, 3, 5});
    auto res = dijkstra(0, 5, E, D);
    return 0;
}
