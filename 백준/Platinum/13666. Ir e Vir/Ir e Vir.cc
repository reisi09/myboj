#include <bits/stdc++.h>
using namespace std;

void DFS(int node,vector<vector<int>>& graph,vector<bool>& vis,stack<int>& st){
    vis[node] = true;
    for(int i : graph[node]){
        if(!vis[i]){
            DFS(i,graph,vis,st);
        }
    }
    st.push(node);
}

void DFS_rev(int node,vector<vector<int>>& graph_rev,vector<bool>& vis,vector<vector<int>>& cycle, int id){
    vis[node] = true;
    cycle[id].emplace_back(node);
    for(int i : graph_rev[node]){
        if(!vis[i]){
            DFS_rev(i,graph_rev,vis,cycle,id);
        }
    }
}
int main(void){
    ios_base::sync_with_stdio(false);
    while(true){
        int v,e; cin>>v>>e;
        if(v == 0 && e == 0){break;}
        vector<vector<int>>graph(10100);
        vector<vector<int>>graph_rev(10101);
        vector<vector<int>>cycle(10101);
        vector<bool>vis(10101,false);
        stack<int>st;
        int id = 0;
        for(int i = 0;i<e;i++){
            int a,b,c; cin>>a>>b>>c;
            graph[a].emplace_back(b);
            graph_rev[b].emplace_back(a);
            if(c == 2){
                graph[b].emplace_back(a);
                graph_rev[a].emplace_back(b);
            }
        }

        for(int i = 1;i<=v;i++){
            if(!vis[i]){
                DFS(i,graph,vis,st);
            }
        }

        fill(vis.begin(),vis.end(),false);

        while(!st.empty()){
            int cur = st.top(); st.pop();
            if(!vis[cur]){
                DFS_rev(cur,graph_rev,vis,cycle,id);
                id++;
            }
        }
        if(id == 1){
            cout<<"1\n";
        }
        else{
            cout<<"0\n";
        }
    }    


    return 0;
}