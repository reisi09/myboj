#include <bits/stdc++.h>
using namespace std;

vector<int> graph[20202];
int color[20202];

bool bfs(int start){
    queue<int> q;
    color[start] = 1; q.push(start);
    while(!q.empty()){
        int cur = q.front(); q.pop();
        for(int nxt : graph[cur]){
            if(color[nxt] == color[cur]) return false;
            if(color[nxt]) continue;
            color[nxt] = 3-color[cur];
            q.push(nxt);
        }
    }
    return true;
}

int main(void){
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int k; cin>>k;
    while(k--){
        int v,e; cin>>v>>e;
        for(int i = 1;i<=v;i++){
            graph[i].clear();
            color[i] = 0;
        }
        for(int i = 0;i<e;i++){
            int a,b; cin>>a>>b;
            graph[a].push_back(b);
            graph[b].push_back(a);
        }
        bool ok = true;
        for(int i = 1;i<=v && ok;i++){
            if(!color[i]) ok = bfs(i);
        }
        cout<<(ok ? "YES" : "NO")<<"\n";
    }
    return 0;
}
