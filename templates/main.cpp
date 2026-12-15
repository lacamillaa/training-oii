#include <vector>
#include <climits>
#include <iostream>

using namespace std;

int main() {
    int reach = 0;
    int N;
    cin >> N;
    vector B = vector(N, 0);
    vector S = vector(N, -1);
    for (int n = 0; n < N; n++) {
        cin >> B[n];
    }
    for (int n = 0; n < N; n++) {
        cin >> S[n];
    }
    vector dp(N, INT_MAX - 1);
    vector origin(N, -1);
    dp[0] = 0;
    for (int tile = 0; tile < N - 1; tile++) {
        if (tile > reach) break;
        int val;
        if (S[tile] == -1) {
            val = tile + B[tile];
        }
        else {
            val = S[tile];
        }
        reach = max(reach, val);
        if (S[tile] == -1) {
            for (int j = 1; j <= B[tile]; j++) {
                if (dp[tile] + 1 < dp[tile + j]) {
                    dp[tile + j] = dp[tile] + 1;
                    origin[tile + j] = tile;
                }
            }
        } else {
            if (dp[tile] < dp[S[tile]]) {
                dp[S[tile]] = dp[tile];
                origin[S[tile]] = tile;
            }
        }
    }
    if (reach != N - 1) cout << -1 << endl;
    else cout << dp[N - 1] << endl;
}
