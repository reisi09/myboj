#include <iostream>
#include <algorithm>
#include <vector>
#include <string>
#include <cstring>
#include <limits.h>
using namespace std;

long long int dp[101000];
int n,k;
int w[1001];
int v[1001];

int main(void){
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>k>>n;
    fill(dp+1,dp+10101,INT_MAX);
    for(int i = 0;i<n;i++){
        cin>>w[i] >> v[i];
    }
    long long ans = INT_MAX;
    for(int i = 0;i<n;i++){
        for(int j = 0; j <= k;j++){
            dp[j + v[i]] = min(dp[j+v[i]],dp[j]+w[i]);
            if(j + v[i] >= k){
                ans = min(ans,dp[j+v[i]]);
            }
        }
    }
    cout<<ans<<"\n";
    return 0;
}
