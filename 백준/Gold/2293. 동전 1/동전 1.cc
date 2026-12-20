#include <iostream>
#include <unordered_map>
#include <vector>
using namespace std;

int main(void){
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int n,k; cin>>n>>k;
    int c[101];

    for(int i = 0;i<n;i++){
        cin>>c[i];
    }
    int dp[10101] = {};

    for(int i = 0;i < n;i++){
        if(c[i] > k){continue; }
        dp[c[i]] ++;
        for(int j = c[i];j<=k;j++){
            dp[j] += dp[j - c[i]];
        }
    }

    cout<<dp[k]<<"\n";

    

    return 0;
}