#include <bits/stdc++.h>
using namespace std;
vector<int>G[32310];
vector<int>degree(32310,0);
int n,m;
void topologicalSort(){
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    priority_queue<int,vector<int>,greater<int>>q;
    for(int i = n;i>0;i--){
        if(!degree[i]){
            q.push(i);
        }
    }
    while(!q.empty()){
        int cur = q.top();
        q.pop();
        cout<<cur<<" ";
        for(int i : G[cur]){
            if(--degree[i] == 0){
                q.push(i);
            }
        }
    }
}
int main(void){
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>n>>m;
    for(int i = 0;i<m;i++){
        int a,b;cin>>a>>b;
        G[a].push_back(b);
        degree[b]++;
    }
    for(int i = 1;i<=n;i++){
        sort(G[i].begin(),G[i].end());
    }
    topologicalSort();
    cout<<"\n";
    return 0;
}
