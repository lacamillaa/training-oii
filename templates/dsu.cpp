using namespace std;

#include <vector>

class DSU {
    int N; // numero di elementi
    vector<int> parent;
    vector<int> size;

public:
    DSU(int N) {
        this->N = N;
        parent.resize(N);
        size.resize(N);
        for (int n = 0; n < N; n++) {
            parent[n] = n;
            size[n] = 1;
        }
    }

    int find_set(int n) {
        if (n == parent[n]) {
            return n;
        }
        parent[n] = find_set(parent[n]);
        return parent[n];
    }

    void union_set(int a, int b) {
        a = find_set(a);
        b = find_set(b);
        if (a != b) {
            if (size[a] < size[b]) {
                swap(a, b);
            }
            parent[b] = a;
            size[a] += size[b];
        }
    }
};
