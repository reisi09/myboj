#include <iostream>
#include <algorithm>
#include <cstring>
using namespace std;

const int INF = 1e9;

int n, m;
pair<int,int> w[1005];
int dp[1005][1005];
int choicePolice[1005][1005];

int dist1[1005];
int dist2[1005];
int between[1005][1005];

int solve(int a, int b) {
    if (a == m || b == m) return 0;

    int &ret = dp[a][b];
    if (ret != -1) return ret;

    int next = max(a, b) + 1;

    int moveA = solve(next, b) + (a == 0 ? dist1[next] : between[a][next]);
    int moveB = solve(a, next) + (b == 0 ? dist2[next] : between[b][next]);

    if (moveA <= moveB) {
        ret = moveA;
        choicePolice[a][b] = 1;
    } else {
        ret = moveB;
        choicePolice[a][b] = 2;
    }

    return ret;
}

int main(void) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;
    for (int i = 1; i <= m; i++) {
        cin >> w[i].first >> w[i].second;
    }

    for (int i = 1; i <= m; i++) {
        dist1[i] = abs(1 - w[i].first) + abs(1 - w[i].second);
        dist2[i] = abs(n - w[i].first) + abs(n - w[i].second);
    }

    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= m; j++) {
            between[i][j] = abs(w[i].first - w[j].first) + abs(w[i].second - w[j].second);
        }
    }

    memset(dp, -1, sizeof(dp));

    cout << solve(0, 0) << '\n';

    int a = 0, b = 0;
    while (max(a, b) < m) {
        int c = choicePolice[a][b];
        cout << c << '\n';
        int next = max(a, b) + 1;
        if (c == 1) a = next;
        else b = next;
    }

    return 0;
}
