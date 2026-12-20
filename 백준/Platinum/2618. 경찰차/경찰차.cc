#include <bits/stdc++.h>
using namespace std;
using pii = pair<int,int>;

int n,w;
pii pos[1010];
int dp[1010][1010];

int dist(pii a,pii b){
    return abs(a.first-b.first)+abs(a.second-b.second);
}

pii where1(int i){ return i ? pos[i] : pii(1,1); }
pii where2(int i){ return i ? pos[i] : pii(n,n); }

int solve(int a,int b){
    int nxt = max(a,b)+1;
    if(nxt > w) return 0;
    int& ret = dp[a][b];
    if(ret != -1) return ret;
    int by1 = solve(nxt,b)+dist(where1(a),pos[nxt]);
    int by2 = solve(a,nxt)+dist(where2(b),pos[nxt]);
    return ret = min(by1,by2);
}

int main(void){
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>n>>w;
    for(int i = 1;i<=w;i++) cin>>pos[i].first>>pos[i].second;
    memset(dp,-1,sizeof(dp));
    cout<<solve(0,0)<<"\n";

    int a = 0,b = 0;
    for(int nxt = 1;nxt<=w;nxt++){
        int by1 = solve(nxt,b)+dist(where1(a),pos[nxt]);
        int by2 = solve(a,nxt)+dist(where2(b),pos[nxt]);
        if(by1 <= by2){cout<<1<<"\n"; a = nxt;}
        else{cout<<2<<"\n"; b = nxt;}
    }
    return 0;
}
