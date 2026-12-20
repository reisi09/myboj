#include <bits/stdc++.h>
using namespace std;
vector<pair<int,int>>node[10001];
vector<bool>vis(10001,false);
int res = 0;
int endnode = 0;

void DFS(int nd,int cost){
    if(vis[nd]){return;}
    vis[nd] = true;
    if(res < cost){
        res = cost;
        endnode = nd;
    }
    for(int i = 0;i<node[nd].size();i++){
        DFS(node[nd][i].first,cost + node[nd][i].second);
    }
}
int main(void){
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;cin>>n;
    for(int i = 0;i<n-1;i++){
        int a,b,c;cin>>a>>b>>c;
        node[a].push_back({b,c});
        node[b].push_back({a,c});
    }
    DFS(1,0);
    res = 0;
    fill(vis.begin(),vis.end(),false);
    DFS(endnode,0);
    cout<<res<<"\n";
    return 0;
}
