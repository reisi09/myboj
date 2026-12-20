#include <bits/stdc++.h>
using namespace std;

const int MAX_SUM = 200000;

int main(void){
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int t; cin>>t;
    while(t--){
        int n; long long e; cin>>n>>e;
        bitset<MAX_SUM+1> can;
        can[0] = 1;
        int total = 0;
        for(int i = 0;i<n;i++){
            int s; cin>>s;
            can |= can<<s;
            total += s;
        }
        long long need = (e+1)/2;
        int ans = -1;
        for(long long sum = need;sum<=total;sum++){
            if(can[sum]){ans = sum; break;}
        }
        if(ans == -1) cout<<"FULL\n";
        else cout<<ans<<"\n";
    }
    return 0;
}
