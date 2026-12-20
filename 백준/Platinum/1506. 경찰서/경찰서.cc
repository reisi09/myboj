#include <bits/stdc++.h>
using namespace std;

void DFS(int node,vector<vector<int>>& graph,stack<int>& st,vector<bool>& vis){
    vis[node] = true;
    for(auto i : graph[node]){
        if(!vis[i]){
            DFS(i,graph,st,vis);
        }
    }
    st.push(node);
}

void DFS_rev(int node,vector<vector<int>>& graph_rev,vector<bool>& vis,vector<vector<int>>& cycle,int id){
    vis[node] = true;
    cycle[id].push_back(node);
    for(int i : graph_rev[node]){
        if(!vis[i]){
            DFS_rev(i,graph_rev,vis,cycle,id);
        }
    }
}

int main(void){
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int n; cin>>n;
    vector<int>cost(n+1);
    vector<vector<int>>graph(1010);
    vector<vector<int>>graph_rev(1010);
    vector<vector<int>>cycle(1010);
    vector<bool>vis(1010,false);
    stack<int>st;
    for(int i = 1;i<=n;i++){
        cin>>cost[i];
    }
    for(int i = 1;i<=n;i++){
        string s; cin>>s;
        for(int j = 0;j<s.size();j++){
            if(s[j] == '1'){
                graph[i].push_back(j+1);
                graph_rev[j+1].push_back(i);
            }
        }
    }

    for(int i = 1;i<=n;i++){
        if(!vis[i]){
            DFS(i,graph,st,vis);
        }
    }

    fill(vis.begin(),vis.end(),false);

    //first DFS
    int id = 1;
    while(!st.empty()){
        int cur = st.top(); st.pop();
        if(!vis[cur]){
            DFS_rev(cur,graph_rev,vis,cycle,id);
            id++;
        }
    }
    long long int cnt = 0;
    for(int i = 1;i<id;i++){
        int mininum = INT_MAX;
        for(auto j : cycle[i]){
            mininum = min(mininum,cost[j]);
        }
        cnt += mininum;
    }
    cout<<cnt;

    return 0;
}