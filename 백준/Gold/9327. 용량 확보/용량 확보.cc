#include <bits/stdc++.h>

using namespace std;

int main(void) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n, e;
        cin >> n >> e;

        vector<int> w(n + 1), v(n + 1);
        for (int i = 1; i <= n; i++) {
            int x;
            cin >> x;
            w[i] = x;
            v[i] = 2 * x;
        }

        int WMAX = 200000;
        vector<int> dp(WMAX + 1, 0);

        for (int i = 1; i <= n; i++) {
            for (int j = WMAX; j >= w[i]; j--) {
                dp[j] = max(dp[j], dp[j - w[i]] + v[i]);
            }
        }

        int ans = INT_MAX;
        for (int j = 0; j <= WMAX; j++) {
            if (dp[j] >= e) {
                ans = j;
                break;
            }
        }

        if (ans == INT_MAX) cout << "FULL\n";
        else cout << ans << "\n";
    }

    return 0;
}
