#include <bits/stdc++.h>
using namespace std;
int n,m;
vector<int>G[32303];
vector<int>degree(32303,0);

void topologicalSort(){
    queue<int>q;
    for(int i = 1;i<=n;i++){
        if(degree[i] == 0){
            q.push(i);
        }
    }
    while(!q.empty()){
        int cur = q.front();
        q.pop();
        cout<<cur<<" ";
        for(int k : G[cur]){
            if(--degree[k] == 0){
                q.push(k);
            }
        }
    }
}
int main(void){
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>n>>m;
    for(int i = 0;i<m;i++){
        int u,v;cin>>u>>v;
        G[u].push_back(v);
        degree[v]++;
    }
    topologicalSort();
    cout<<"\n";
    return 0;
}
