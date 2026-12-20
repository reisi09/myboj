#include <bits/stdc++.h>
using namespace std;
int n,x,y;
vector<pair<int, int>>G[100010];
bool vis[100010] = {false,};
void DFS(int node, int cost,int most){
    if(node == y){
        cout<<cost-most<<"\n";
        return;
    }
    vis[node] = true;
    for(pair<int,int> i  : G[node]){
        if(!vis[i.first]){
            DFS(i.first,cost+i.second,max(most,i.second));
        }
    }
}
int main(void){
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>n>>x>>y;
    for(int i = 0;i<n-1;i++){
        int a,b,c;cin>>a>>b>>c;
        G[a].push_back({b,c});
        G[b].push_back({a,c});
    }
    DFS(x,0,0);
    return 0;
}
