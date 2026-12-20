#include <bits/stdc++.h>
using namespace std;


void BFS(int start, vector<vector<int>>&graph,int color[]){
    queue<int>q;
    q.push(start);
    color[start] = 1;
    
    while(!q.empty()){
        int temp = q.front();
        q.pop();
        
        for(auto nxt: graph[temp]){
            if(color[nxt] == 0){
                q.push(nxt);
                
                if(color[temp] == 1){
                    color[nxt] = 2;
                }
                else if(color[temp] == 2){
                    color[nxt] = 1;
                }
            }
        }
    }
}

bool check(vector<vector<int>>&graph,int color[],int v){
    for(int i = 1;i<=v;i++){
        for(auto nxt  : graph[i]){
            if(color[i] == color[nxt]){
                return false;
            }
        }
    }
    return true;
}

int main(void){
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int t; cin>>t;
    while(t--){
        int v,e; cin>>v>>e;
        vector<vector<int>>graph(v+1);
        for(int i =0; i<e;i++){
            int a,b; cin>>a>>b;
            graph[a].emplace_back(b);
            graph[b].emplace_back(a);
        }
        int color[v+1] = {};
        memset(color, 0, sizeof(color));
        for(int i = 1; i <=v;i++ ){
            if(color[i] == 0){
                BFS(i,graph,color);
            }
        }
        
        if(check(graph,color,v)){
            cout<<"YES\n";
        }
        else{
            cout<<"NO\n";
        }
      
    }
    
    
    return 0;
}