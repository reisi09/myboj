#include <bits/stdc++.h>
using namespace std;

void DFS(int node, int depth, vector<vector<int>>& graph, vector<int>& vis, vector<int>& dep, vector<int>& par) {
    vis[node] = 1;
    dep[node] = depth;
    for(auto nxt : graph[node]) {
        if(vis[nxt]) continue;
        par[nxt] = node;
        DFS(nxt, depth + 1, graph, vis, dep, par);
    }
}

int LCA(int a, int b, vector<int>& dep, vector<int>& par) {
    while(dep[a] != dep[b]) {
        if(dep[a] > dep[b]) {
            a = par[a];
        } else {
            b = par[b];
        }
    }
    
    while(a != b) {
        a = par[a];
        b = par[b];
    }
    
    return a;
}

int main(void) {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int t; 
    cin >> t;
    
    while(t--) {
        int n; 
        cin >> n;
        
        vector<vector<int>> graph(n + 1);
        vector<int> hasParent(n + 1, 0);
        
        for(int j = 0; j < n - 1; j++) {
            int p, q; 
            cin >> p >> q;
            graph[p].push_back(q);
            graph[q].push_back(p);
            hasParent[q] = 1;
        }
        
        int root = 1;
        for(int i = 1; i <= n; i++) {
            if(!hasParent[i]) {
                root = i;
                break;
            }
        }
        
        vector<int> vis(n + 1, 0);
        vector<int> dep(n + 1, 0);
        vector<int> par(n + 1, 0);
        
        DFS(root, 0, graph, vis, dep, par);
        
        int a, b; 
        cin >> a >> b;
        cout << LCA(a, b, dep, par) << "\n";
    }
    
    return 0;
}