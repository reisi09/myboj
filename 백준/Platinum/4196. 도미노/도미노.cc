#include <iostream>
#include <vector>
#include <stack>
#include <algorithm>
using namespace std;

void dfs(int node, vector<vector<int>>& graph, vector<int>& visit, stack<int>& stk) {
    visit[node] = 1;
    for (int next : graph[node]) {
        if (!visit[next]) {
            dfs(next, graph, visit, stk);
        }
    }
    stk.push(node);
}

void reverse_dfs(int node, vector<vector<int>>& reverse_graph, vector<int>& visit, vector<int>& scc, vector<int>& ids, int idx) {
    visit[node] = 1;
    ids[node] = idx;
    scc.push_back(node);
    for (int next : reverse_graph[node]) {
        if (!visit[next]) {
            reverse_dfs(next, reverse_graph, visit, scc, ids, idx);
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int T;
    cin >> T;
    while (T--) {
        int N, M;
        cin >> N >> M;
        
        vector<vector<int>> graph(N + 1);
        vector<vector<int>> reverse_graph(N + 1);
        
        for (int i = 0; i < M; ++i) {
            int x, y;
            cin >> x >> y;
            graph[x].push_back(y);
            reverse_graph[y].push_back(x);
        }
        
        stack<int> stk;
        vector<int> visit(N + 1, 0);
        
      
        for (int i = 1; i <= N; ++i) {
            if (!visit[i]) {
                dfs(i, graph, visit, stk);
            }
        }
        
        int idx = 0;
        vector<int> ids(N + 1, -1);
        visit.assign(N + 1, 0);
        
        
   
        while (!stk.empty()) {
            int node = stk.top();
            stk.pop();
            if (!visit[node]) {
                vector<int> scc;
                reverse_dfs(node, reverse_graph, visit, scc, ids, idx);
                ++idx;
            }
        }
        
        vector<int> scc_indegree(idx, 0);
        
       
        for (int i = 1; i <= N; ++i) {
            for (int next : graph[i]) {
                if (ids[i] != ids[next]) {
                    ++scc_indegree[ids[next]];
                }
            }
        }
        
        int cnt = 0;
        for (int i = 0; i < idx; ++i) {
            if (scc_indegree[i] == 0) {
                ++cnt;
            }
        }
        
        cout << cnt << "\n";
    }
    
    return 0;
}
