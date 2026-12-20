#include <iostream>
#include <queue>
#include <vector>
#include <cmath>
#include <algorithm>
#include <stack>

using namespace std;

void DFS(int x, vector<bool>& vis, vector<vector<int>>& graph, stack<int>& st) {
    vis[x] = true;
    for (int i : graph[x]) {
        if (!vis[i]) {
            DFS(i, vis, graph, st);
        }
    }
    st.push(x);
}

void DFS_rev(int x, vector<bool>& vis, vector<vector<int>>& graph_rev, vector<vector<int>>& cycle, int id) {
    vis[x] = true;
    cycle[id].emplace_back(x);
    for (int i : graph_rev[x]) {
        if (!vis[i]) {
            DFS_rev(i, vis, graph_rev, cycle, id);
        }
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int v, e;
    cin >> v >> e;
    
    vector<vector<int>> graph(v + 1);
    vector<vector<int>> graph_rev(v + 1);
    vector<bool> vis(v + 1, false);
    vector<vector<int>> cycle(v + 1);
    stack<int> st;
    
    for (int i = 0; i < e; i++) {
        int a, b;
        cin >> a >> b;
        graph[a].push_back(b);
        graph_rev[b].push_back(a);
    }
    
    for (int i = 1; i <= v; i++) {
        if (!vis[i]) {
            DFS(i, vis, graph, st);
        }
    }
    // 첫 번째 DFS 완료
    
    fill(vis.begin(), vis.end(), false);
    int id = 0;
    while (!st.empty()) {
        int cur = st.top();
        st.pop();
        if (!vis[cur]) {
            DFS_rev(cur, vis, graph_rev, cycle, id);
            id++;
        }
    }
    // 두 번째 DFS 완료
    
    vector<int> indegree(id, 0);
    vector<int> ids(v + 1);
    
    for (int i = 0; i < id; i++) {
        for (int nxt : cycle[i]) {
            ids[nxt] = i;
        }
    }
    
    for (int i = 1; i <= v; i++) {
        for (int nxt : graph[i]) {
            if (ids[nxt] != ids[i]) {
                indegree[ids[nxt]]++;
            }
        }
    }
    
    if (count(indegree.begin(), indegree.end(), 0) > 1) {
        cout << "0\n";
        return 0;
    }
    
    vector<int> ans;
    for (int i = 1; i <= v; i++) {
        if (indegree[ids[i]] == 0) {
            ans.push_back(i);
        }
    }
    
    if (ans.empty()) {
        cout << "0\n";
    } else {
        cout << ans.size() << "\n";
        sort(ans.begin(), ans.end());
        for (int i = 0; i < ans.size(); i++) {
            cout << ans[i] << " ";
        }
    }
    
    return 0;
}
