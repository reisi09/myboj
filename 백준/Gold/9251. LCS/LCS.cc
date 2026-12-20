#include <iostream>
#include <algorithm>
#include <vector>
#include <string>
#include <cstring>
using namespace std;

int dp[1001][1001];
string a,b;
int main(void){
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>a>>b;
    int a_len = a.size(), b_len = b.size();
    memset(dp,0,sizeof(dp));
    a = " " + a;
    b = " " + b;
    for(int i = 1;i<=a_len;i++){
        for(int j = 1;j<=b_len;j++){
            if(a[i] == b[j]){
                dp[i][j] = dp[i-1][j-1] + 1;
            }
            else{
                dp[i][j] = max(dp[i-1][j],dp[i][j-1]);
            }
        }
    }

    cout<<dp[a_len][b_len];

    return 0;
}
