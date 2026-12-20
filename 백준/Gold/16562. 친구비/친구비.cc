#include <bits/stdc++.h>
using namespace std;
int par[10010];
int cost[10010] = {};
bool vis[10010] = {false,};
int n,m,k;
void init(){
    for(int i =1 ; i<=n;i++){
        par[i] = i;
    }
}
int find (int x) {
    if(par[x]==x) return x;
    return par[x] = find(par[x]);
}
void unite(int x, int y) {
    x = find(x); y = find(y);
    if(x==y) return ;
    if(cost[x] > cost[y]){
        par[x] = y;
    }
    else{
        par[y] = x;
    }
}

int main(void){
    cin>>n>>m>>k;
    init();
    for(int i = 1;i<=n;i++){
        cin>>cost[i];
    }
    for(int i = 0;i<m;i++){
        int a,b;cin>>a>>b;
        unite(a,b);
    }
    int res = 0;
    for(int i = 1;i<=n;i++){
        int cur = find(i);
        if(!vis[cur]){
            res += cost[cur];
            vis[cur] = true;
        }
    }
    if(k < res){
        cout<<"Oh no\n";
    }
    else{
        cout<<res<<"\n";
    }
    return 0;
}
