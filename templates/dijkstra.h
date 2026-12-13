#ifndef TEMPLATES_DIJKSTRA_H
#define TEMPLATES_DIJKSTRA_H

#include <vector>

std::vector<std::pair<int, unsigned long long>> dijkstra(int start_node, int N,
    std::vector<std::pair<int, int>>& E, std::vector<unsigned long long>& D);

#endif