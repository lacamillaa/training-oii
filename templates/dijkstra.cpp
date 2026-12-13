#include "dijkstra.h"

using namespace std;

#include <climits>
#include <queue>

#define DISTANCE_NODE pair<int, int>

vector<pair<int, unsigned long long>> dijkstra(int start_node, const int N,
    vector<pair<int, int>>& E, vector<unsigned long long>& D) {
    vector<vector<pair<int, int>>> adj(N);
    for (int e = 0; e < E.size(); e++) {
        auto [x, y] = E[e];
        adj[x].push_back(make_pair(y, D[e]));
        adj[y].push_back(make_pair(x, D[e]));
    }
    vector result(N, make_pair(-1, ULLONG_MAX));
    result[start_node] = make_pair(-1, 0);
    vector<bool> visited(N);
    priority_queue<DISTANCE_NODE, vector<DISTANCE_NODE>, greater<DISTANCE_NODE>> visit;
    visit.push(make_pair(0, start_node));
    while (!visit.empty()) {
        auto [dist, node] = visit.top();
        visit.pop();
        if (!visited[node]) {
            visited[node] = true;
            for (auto [neighbor, edge_cost] : adj[node]) {
                if (dist + edge_cost < result[neighbor].second) {
                    result[neighbor] = make_pair(node, dist + edge_cost);
                    visit.push(make_pair(dist + edge_cost, neighbor));
                }
            }
        }
    }
    return result;
}
