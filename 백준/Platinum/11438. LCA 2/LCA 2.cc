#include <bits/stdc++.h>
using namespace std;

void DFS(int node, int depth, vector<vector<int>>& graph, vector<bool>& vis, vector<int>& par, vector<int>& dep){
    vis[node] = true;
    dep[node] = depth;
    for(auto nxt : graph[node]){
        if(!vis[nxt]){
            par[nxt] = node;
            DFS(nxt, depth + 1, graph, vis, par, dep);
        }
    }
}

int lift(int a, int b, long long optimize[][19], int LOG){
    for(int i = 0; i <= LOG; i++){
        if(b & (1 << i)){
            a = optimize[a][i];
            if(a == -1) break;
        }
    }
    return a;
}

int LCA(int a, int b, vector<int>& par, vector<int>& dep, long long optimize[][19], int LOG){
    if(dep[a] < dep[b]) swap(a, b);
    a = lift(a, dep[a] - dep[b], optimize, LOG);
    if(a == b) return a;
    
    for(int i = LOG; i >= 0; i--){
        if(optimize[a][i] != -1 && optimize[a][i] != optimize[b][i]){
            a = optimize[a][i];
            b = optimize[b][i];
        }
    }
    return optimize[a][0];
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    int Log = 17;
    vector<vector<int>> graph(n + 1);
    vector<bool> vis(n + 1, false);
    vector<int> par(n + 1, -1);
    vector<int> dep(n + 1, 0);
    long long optimize[101010][19];
    memset(optimize, -1, sizeof(optimize));

    for(int i = 0; i < n - 1; i++){
        int a, b;
        cin >> a >> b;
        graph[a].push_back(b);
        graph[b].push_back(a);
    }

    DFS(1, 0, graph, vis, par, dep);

    for(int i = 1; i <= n; i++) optimize[i][0] = par[i];
    for(int j = 1; j <= Log; j++){
        for(int i = 1; i <= n; i++){
            if(optimize[i][j - 1] != -1){
                optimize[i][j] = optimize[optimize[i][j - 1]][j - 1];
            }
        }
    }

    int m;
    cin >> m;
    for(int i = 0; i < m; i++){
        int a, b;
        cin >> a >> b;
        cout << LCA(a, b, par, dep, optimize, Log) << "\n";
    }

    return 0;
}
