#include <iostream>

#include "topological_sort.h"

using namespace std;

int main() {
    auto E = vector<pair<int, int>>({
        {0, 1}, {0, 2}, {0, 3}, {0, 4},
        {1, 4}, {3, 4}
    });
    auto res = topological_sort(5, E);
    return 0;
}
