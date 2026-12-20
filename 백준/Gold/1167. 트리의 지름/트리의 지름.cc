#include <bits/stdc++.h>
using namespace std;
int n;
vector<pair<int,int> >G[100010];
bool vis[100010] = {false,};
int res = 0,nod = 0;
void DFS(int st,int cost){
    if(vis[st]){return;}
    vis[st] = true;
    if(res < cost){
        res = cost;
        nod = st;
    }
    for(pair<int,int> nxt : G[st]){
        DFS(nxt.first, nxt.second+cost);
    }
}
int main(void){
    ios_base::sync_with_stdio(false);
    cout.tie(nullptr);
    cin>>n;
    int sta = 0;
    for(int i = 0;i<n;i++){
        int node;cin>>node;
        while(true){
            int a;cin>>a;
            if(a == -1){
                break;
            }
            int b; cin>>b;
            G[node].push_back({a,b});
            G[a].push_back({node,b});
        }
    }
    DFS(1,0);
    memset(vis, 0, sizeof(vis));
    res = 0;
    DFS(nod,0);
    cout<<res<<"\n";
    return 0;
}
