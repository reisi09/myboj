#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int t,dp[105][105][2];

int main(void){
    ios_base::sync_with_stdio(false); cin.tie(nullptr);
    cin >> t;
    dp[1][0][0]=1, dp[1][0][1] = 1; //크기 s , 인접 비트수 k, 끝자리가 0 또는 1
    for(int i=2; i<101; i++) {
        for(int j=0; j<i; j++) {
            dp[i][j][0] = dp[i-1][j][0]+dp[i-1][j][1]; 
            dp[i][j][1] = dp[i-1][j][0]+dp[i-1][j-1][1];
        }
    }
    while (t--) {
        int a, b; cin >> a >> b;
        cout << dp[a][b][0]+dp[a][b][1] << "\n";
    }
}
