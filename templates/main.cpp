#include <iostream>

using namespace std;

#include "dsu.cpp"

int main() {
    DSU dsu = DSU(6);
    dsu.union_set(3, 4);
    cout << (dsu.find_set(3) == dsu.find_set(4)) << endl; // 1 (true)
    cout << (dsu.find_set(1) == dsu.find_set(4)) << endl; // 0 (false)
    return 0;
}
