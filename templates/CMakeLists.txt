cmake_minimum_required(VERSION 4.4)
project(templates)

set(CMAKE_CXX_STANDARD 20)

add_executable(templates main.cpp
        dijkstra.cpp
        topological_sort.cpp
        segment_tree.cpp
        trie.cpp
        accumulated_count.cpp
        dsu.cpp
        movement.cpp
)
