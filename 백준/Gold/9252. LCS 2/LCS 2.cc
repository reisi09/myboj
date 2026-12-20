#include <iostream>
#include <algorithm>
#include <vector>
#include <string>
#include <cstring>
using namespace std;

int dp[1001][1001];
string a, b;

int main(void) {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> a >> b;
    int a_len = a.size(), b_len = b.size();
    memset(dp, 0, sizeof(dp));

    for (int i = 1; i <= a_len; i++) {
        for (int j = 1; j <= b_len; j++) {
            if (a[i-1] == b[j-1]) {
                dp[i][j] = dp[i-1][j-1] + 1;
            } else {
                dp[i][j] = max(dp[i-1][j], dp[i][j-1]);
            }
        }
    }

    cout << dp[a_len][b_len] << "\n";

    string lcs = "";
    int i = a_len, j = b_len;

    while (i > 0 && j > 0) {
        if (a[i-1] == b[j-1]) {
            lcs += a[i-1];
            i--;
            j--;
        } else if (dp[i-1][j] >= dp[i][j-1]) {
            i--;
        } else {
            j--;
        }
    }

    reverse(lcs.begin(), lcs.end());

    if (!lcs.empty()) {
        cout << lcs << "\n";
    }

    return 0;
}
