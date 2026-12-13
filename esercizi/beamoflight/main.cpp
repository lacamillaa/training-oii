// NOTE: it is recommended to use this even if you don't understand the following code.

#include <cmath>
#include <fstream>
#include <iostream>
#include <map>
#include <string>
#include <vector>
#include <cmath>
#include <numeric>
#include <unordered_set>
#include <queue>

using namespace std;

#define COORDS pair<int, int>

COORDS compute_square(double X, double Y) {
    return make_pair(floor(X), floor(Y));
}

int main() {
    // uncomment the two following lines if you want to read/write from files
    ifstream cin("input.txt");
    ofstream cout("output.txt");

    // fast input/output, needed for Q up to 200000
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int N, M;
    cin >> N >> M;

    int X0, Y0, XV, YV;
    cin >> X0 >> Y0 >> XV >> YV;

    int Q;
    cin >> Q;

    vector<int> XQ(Q);
    vector<int> YQ(Q);
    map<COORDS, bool> crossed_squares;
    for (int i = 0; i < Q; ++i) {
        int X, Y;
        cin >> X >> Y;
        XQ[i] = X;
        YQ[i] = Y;
    }
    double m = (double)XV / YV;
    double m0 = m;
    double q = X0 - m * Y0;
    double q0 = q;
    double X = X0;
    double Y = Y0;

    using Key = std::tuple<double, double, bool, bool>;
    struct TupleHash {
        size_t operator()(const Key& t) const {
            size_t seed = 0;
            auto combine = [&seed](size_t h) {
                seed ^= h + 0x9e3779b97f4a7c15ULL + (seed << 6) + (seed >> 2);
            };
            combine(hash<double>()(get<0>(t)));
            combine(hash<double>()(get<1>(t)));
            combine(hash<bool>()(get<2>(t)));
            combine(hash<bool>()(get<3>(t)));
            return seed;
        }
    };
    struct CoordsHash {
        size_t operator()(const COORDS& c) const {
            size_t seed = 0;
            auto combine = [&seed](size_t h) {
                seed ^= h + 0x9e3779b97f4a7c15ULL + (seed << 6) + (seed >> 2);
            };
            combine(hash<int>()(c.first));
            combine(hash<int>()(c.second));
            return seed;
        }
    };

    unordered_set<Key, TupleHash> visited_segments;
    COORDS current_square = compute_square(X, Y);
    COORDS next_square = current_square;
    short int check_borders = 9;
    auto GCD = abs(gcd(XV, YV));
    auto XVm = XV / GCD;
    auto YVm = YV / GCD;
    while ((m == m0 && q == q0 && XV > 0 && YV > 0 && X != X0 && Y != Y0) ||
        !visited_segments.contains(make_tuple(m, q, XV > 0, YV > 0))) {
        short int crossed_borders = 0;
        auto Xstart = X = next_square.first;
        auto Ystart = Y = next_square.second;
        // ogni iterazione del while rappresenta una retta
        // 1. selezione dei quadrati
        // 1a. crossed_borders è uguale a 0
        // viene aggiunto un bit a 1 a ogni bordo attraversato
        vector<pair<int, int>> relative_movements;
        while (next_square.first * next_square.second >= 1
            && next_square.first <= N && next_square.second <= M) {
            // il bit è (=0) se è da controllare
            current_square = next_square;
            double x_intersect = current_square.first;
            double y_intersect = current_square.second;
            for (short dir = 0; dir < 4; dir++) {
                bool isset = (check_borders & (1 << dir)) != 0;
                if (isset) continue;
                if (dir % 2 == 0) {
                    // si tratta di un muro verticale
                    // equazione:    | x = Xm
                    //               | x = my + q
                    int Xm = current_square.first + (dir == 2);
                    y_intersect = (Xm - q) / m;
                    if (y_intersect >= current_square.second
                        && y_intersect <= current_square.second + 1) {
                        // c'è un'intersezione con questo muro
                        crossed_borders ^= (short)(1 << dir);
                        Y = y_intersect;
                        }
                }
                else {
                    // x = m * Ym + q
                    int Ym = current_square.second + (dir == 1);
                    x_intersect = m * Ym + q;
                    if (x_intersect >= current_square.first
                        && x_intersect <= current_square.first + 1) {
                        crossed_borders ^= (short)(1 << dir);
                        X = x_intersect;
                        }
                }
            }
            // aggiunta del current square ai quadrati selezionati
            // controllo dei muri attraversati
            auto [curr_x, curr_y] = current_square;
            relative_movements.push_back(make_pair(curr_x - Xstart, curr_y - Ystart));
            // calcola il quadrato successivo
            short last_border;
            for (int dir = 0; dir < 4; dir++) {
                if ((crossed_borders & (1 << dir)) != 0) {
                    switch (dir) {
                        case 0:
                            curr_x -= 1;
                            break;
                        case 1:
                            curr_y += 1;
                            break;
                        case 2:
                            curr_x += 1;
                            break;
                        case 3:
                            curr_y -= 1;
                            break;
                        default:
                            break;
                    }
                    last_border = dir;
                }
            }
            next_square = make_pair(curr_x, curr_y);
            // inversione dei bordi attraversati
            if ((crossed_borders & crossed_borders - 1) == 0) {
                // potenza di 2: un solo bordo attraversato
                last_border = (last_border + 2) % 4;
                check_borders = (1 << last_border);
            }
            else {
                check_borders = crossed_borders ^ 15;
            }
            crossed_borders = 0;
            crossed_squares[current_square] = true;
            if (X == X0 && Y == Y0 && XV > 0 && YV > 0 && q == q0) break;
        }
        // 2. inserimento nelle rette visitate
        visited_segments.insert(make_tuple(m, q, XV > 0, YV > 0));
        // 3. calcolo della nuova retta
        // 3a. riflessione sul muro orizzontale
        check_borders = 0;
        if (X == 1 || X == N + 1) {
            check_borders ^= (1 << (YV > 0 ? 3 : 1));
            check_borders ^= (1 << (X == 1 ? 0 : 2));
            XV *= -1;
            if (X == 1) {
                next_square.first += 1;
            }
            if (X == N + 1) {
                next_square.first -= 1;
            }
        }
        // 3b. muro verticale
        if (Y == 1 || Y == M + 1) {
            check_borders ^= (1 << (XV > 0 ? 0 : 2));
            check_borders ^= (1 << (Y == 1 ? 3 : 1));
            YV *= -1;
            if (Y == 1) {
                next_square.second += 1;
            }
            if (Y == M + 1) {
                next_square.second -= 1;
            }
        }
        // 3c. angolo
        if ((X == 1 || X == N + 1) && (Y == 1 || Y == M + 1)) {
            m = m0;
            q = q0;
            XV = -abs(XV);
            YV = -abs(YV);
            check_borders = 6;
            next_square.first = X0 - 1;
            next_square.second = Y0 - 1;
        }
        else {
            m = (double)XV / YV;
            q = X - m * Y;
        }
    }

    for (int i = 0; i < Q; i++) {
        if (crossed_squares[make_pair(XQ[i], YQ[i])]) cout << "YES";
        else cout << "NO";
        cout << endl;
    }

    return 0;
}