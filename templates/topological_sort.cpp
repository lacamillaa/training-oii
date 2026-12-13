#include "topological_sort.h"

#include <stack>

using namespace std;

vector<int> topological_sort(int N, vector<pair<int, int>>& E) {
    vector<int> result;
    vector<vector<int>> adj(N);
    vector<int> entry_nodes(N);
    for (auto [x, y] : E) {
        adj[x].push_back(y);
        entry_nodes[y]++;
    }
    stack<int> visit_nodes;
    for (int n = 0; n < N; n++) {
        if (entry_nodes[n] == 0) visit_nodes.push(n);
    }
    while (!visit_nodes.empty()) {
        auto node = visit_nodes.top();
        visit_nodes.pop();
        result.push_back(node);
        for (auto neighbor : adj[node]) {
            entry_nodes[neighbor]--;
            if (entry_nodes[neighbor] == 0) {
                visit_nodes.push(neighbor);
            }
        }
    }
    return result;
}
