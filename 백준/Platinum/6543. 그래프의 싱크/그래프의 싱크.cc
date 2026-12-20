#include <bits/stdc++.h>
using namespace std;

void DFS(int now, const vector<vector<int>>& graph, vector<bool>& visited, vector<int>& rev_search_seq) {
    visited[now] = true;
    for (int next : graph[now]) {
        if (!visited[next]) {
            DFS(next, graph, visited, rev_search_seq);
        }
    }
    rev_search_seq.push_back(now);
}

void DFS_rev(int now, int id, const vector<vector<int>>& rev_graph, vector<bool>& rev_visited, vector<vector<int>>& SCC, vector<int>& SCC_id) {
    rev_visited[now] = true;
    SCC[id].push_back(now);
    SCC_id[now] = id;
    for (int next : rev_graph[now]) {
        if (!rev_visited[next]) {
            DFS_rev(next, id, rev_graph, rev_visited, SCC, SCC_id);
        } else if (SCC_id[next] != id) {
            SCC[SCC_id[next]].clear();
        }
    }
}

void solve(int V, int E, const vector<vector<int>>& graph, const vector<vector<int>>& rev_graph) {
    vector<bool> visited(V + 1, false);
    vector<int> rev_search_seq;

    for (int i = 1; i <= V; i++) {
        if (!visited[i]) {
            DFS(i, graph, visited, rev_search_seq);
        }
    }

    vector<vector<int>> SCC(V + 1);
    vector<int> SCC_id(V + 1, 0);
    vector<bool> rev_visited(V + 1, false);
    int scc_id = 0;

    for (int i = rev_search_seq.size() - 1; i >= 0; i--) {
        int now = rev_search_seq[i];
        if (!rev_visited[now]) {
            DFS_rev(now, scc_id, rev_graph, rev_visited, SCC, SCC_id);
            scc_id++;
        }
    }

    vector<int> res;
    for (int i = 0; i < scc_id; i++) {
        for (int node : SCC[i]) {
            res.push_back(node);
        }
    }

    sort(res.begin(), res.end());
    for (int w : res) {
        cout << w << " ";
    }
    cout << "\n";
}

void init(int V, vector<vector<int>>& graph, vector<vector<int>>& rev_graph, vector<vector<int>>& SCC, vector<int>& rev_search_seq, vector<int>& SCC_id, vector<bool>& visited, vector<bool>& rev_visited) {
    for (int i = 0; i <= V; i++) {
        graph[i].clear();
        rev_graph[i].clear();
        SCC[i].clear();
    }
    rev_search_seq.clear();
    fill(SCC_id.begin(), SCC_id.end(), 0);
    fill(visited.begin(), visited.end(), false);
    fill(rev_visited.begin(), rev_visited.end(), false);
}

void input() {
    int V, E;
    while (true) {
        cin >> V;
        if (V == 0) break;
        cin >> E;

        vector<vector<int>> graph(V + 1);
        vector<vector<int>> rev_graph(V + 1);

        for (int i = 0; i < E; i++) {
            int a, b;
            cin >> a >> b;
            graph[a].push_back(b);
            rev_graph[b].push_back(a);
        }

        solve(V, E, graph, rev_graph);

        vector<vector<int>> SCC(V + 1);
        vector<int> rev_search_seq;
        vector<int> SCC_id(V + 1, 0);
        vector<bool> visited(V + 1, false);
        vector<bool> rev_visited(V + 1, false);
        init(V, graph, rev_graph, SCC, rev_search_seq, SCC_id, visited, rev_visited);
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);

    input();

    return 0;
}
