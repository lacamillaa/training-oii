#include <iostream>
#include <vector>

using namespace std;

#include "accumulated_count.h"

int main() {
    vector<vector<unsigned long long>> count = {
        {0, 1, 0, 0, 5, 1, 3},
        {0, 1, 2, 0, 4, 2, 9},
        {0, 0, 0, 0, 7, 1, 0},
        {1, 2, 6, 3, 2, 0, 1}
    };
    auto acc = accumulate(count, 4, 7);
    cout << acc[3][6] << endl;
    auto res = answer_query(acc, 0, 3, 0, 2);
    cout << res << endl;
    return 0;
}
