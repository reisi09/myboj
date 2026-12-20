#include <iostream>
#include <vector>
#include <climits>
#include <cstring>

using namespace std;

vector<vector<pair<int, int>>> graph;
vector<pair<int, int>> queries;
vector<bool> visited;
int ans;

void dfs(int current, int end, int sum) {
    if (current == end) {
        ans = sum;
        return;
    }

    visited[current] = true;

    for (auto edge : graph[current]) {
        int next = edge.first;
        int new_sum = sum + edge.second;

        if (!visited[next]) {
            dfs(next, end, new_sum);
        }
    }

    
}

int main(void) {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    cin >> N >> M;

    graph.resize(N + 1);
    visited.resize(N + 1, false);

    for (int i = 0; i < N - 1; i++) {
        int a, b, c;
        cin >> a >> b >> c;
        graph[a].emplace_back(b, c);
        graph[b].emplace_back(a, c);
    }

    for (int i = 0; i < M; i++) {
        int a, b;
        cin >> a >> b;
        queries.emplace_back(a, b);
    }

    for (auto q : queries) {
        int start = q.first;
        int end = q.second;

        fill(visited.begin(), visited.end(), false);
        ans = INT_MAX;
        dfs(start, end, 0);

        cout << ans << "\n";
    }

    return 0;
}
