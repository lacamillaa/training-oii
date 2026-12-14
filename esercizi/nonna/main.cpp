#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

int mangia(int N, int K, int P[]) {
    const unsigned long long INF = ULLONG_MAX;
    vector dp(K + 1, INF);
    dp[0] = 0;

    for (int i = 0; i < N; i++) {
        int p = P[i];
        for (int j = K; j >= 0; j--) {
            if (dp[j] == INF) continue;
            int t = min(K, j + p);
            dp[t] = min(dp[t], dp[j] + p);
        }
    }
    return (int) dp[K];
}

int main() {
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);

    int N, K;
    cin >> N >> K;

    int P[N];
    for(int n = 0; n < N; n++) {
        cin >> P[n];
    }

    cout << mangia(N, K, P) << endl;

    return 0;
}
