#include <stdio.h>
#include <fstream>
#include <iostream>
#include <queue>
#include <stack>
#include <vector>

using namespace std;

#define COORDS pair<int, int>

COORDS move(int X, int Y, short dir) {
    switch (dir) {
        case 0:
            return make_pair(X + 1, Y);
        case 1:
            return make_pair(X, Y + 1);
        case 2:
            return make_pair(X - 1, Y);
        case 3:
            return make_pair(X, Y - 1);
        default:
            return make_pair(X, Y);
    }
}

int mancanti(int R, int C, char** map) {
    queue<COORDS> to_visit;
    for (int r = 1; r < R - 1; r++) {
        for (int c = 1; c < C - 1; c++) {
            if (map[r][c] != '#') {
                to_visit.push(make_pair(c, r));
            }
        }
    }
    int room_num = 0;
    vector visited(R, vector(C, false));
    while (!to_visit.empty()) {
        auto [start_x, start_y] = to_visit.front();
        to_visit.pop();
        if (!visited[start_y][start_x]) {
            visited[start_y][start_x] = true;
            bool found_ext = false;
            // esplora tutti i vicini
            stack<COORDS> neighbors;
            neighbors.push(make_pair(start_x, start_y));
            while (!neighbors.empty()) {
                auto [x, y] = neighbors.top();
                neighbors.pop();
                if ((x == start_x && y == start_y) || !visited[y][x]) {
                    visited[y][x] = true;
                    if (!found_ext && map[y][x] == '@') {
                        found_ext = true;
                        room_num--;
                    }
                    for (short dir = 0; dir < 4; dir++) {
                        auto [x1, y1] = move(x, y, dir);
                        if (x1 >= 0 && y1 >= 0 && x1 < C && y1 < R
                            && !visited[y1][x1] && map[y1][x1] != '#'
                            && !(x1 == start_x && y1 == start_y)) {
                            neighbors.push(make_pair(x1, y1));
                        }
                    }
                }
            }
            room_num++;
        }
    }
    return room_num;
}

int main() {
    ifstream cin("input.txt");
    ofstream cout("output.txt");
    int R, C;
    cin >> R >> C;
    auto map = (char**) malloc(R * sizeof(char*));
    for(int i = 0; i < R; i++) {
        map[i] = (char*) malloc(C * sizeof(char*));
        for (int c = 0; c < C; c++) {
            cin >> map[i][c];
        }
    }

    cout << mancanti(R, C, map) << endl;
    return 0;
}
