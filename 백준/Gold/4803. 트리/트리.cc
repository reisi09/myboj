#include <bits/stdc++.h>
using namespace std;

vector<int> G[1100];
vector<pair<int, int>> par; // {parent, component size}
int n, m;
bool vis[1101];
bool cycle;

void init() {
    par.resize(n + 1, {0, 0});
    for (int i = 1; i <= n; i++) {
        par[i] = {i, 0}; // Initialize each node as its own parent
        G[i].clear();
    }
    fill(vis, vis + n + 1, false);
    cycle = false;
}

int find(int x) {
    if (par[x].first == x) return x;
    return par[x].first = find(par[x].first);
}

void unite(int a, int b) {
    a = find(a);
    b = find(b);
    if (a != b) {
        par[a].first = b;
    }
}

void DFS(int x, int parent) {
    vis[x] = true;
    for (int i : G[x]) {
        if (!vis[i]) {
            DFS(i, x);
        } else if (i != parent) {
            cycle = true;
        }
    }
}

bool judge_cycle(int x) {
    fill(vis, vis + n + 1, false);
    cycle = false;
    DFS(x, -1);
    return cycle;
}

int main(void) {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    while (true) {
        cin >> n >> m;
        if (n == 0 && m == 0) break;

        init();

        for (int i = 0; i < m; i++) {
            int a, b;
            cin >> a >> b;
            if (find(a) == find(b)) {
                par[find(a)].second++;
            } else {
                unite(a, b);
            }
            G[a].push_back(b);
            G[b].push_back(a);
        }

        unordered_set<int> unique_parents;
        for (int i = 1; i <= n; i++) {
            unique_parents.insert(find(i));
        }

        int cnt = 0;
        for (int parent : unique_parents) {
            if (!judge_cycle(parent)) {
                cnt++;
            }
        }

        cout << "Case " << t << ": ";
        if (cnt > 1) {
            cout << "A forest of " << cnt << " trees.\n";
        } else if (cnt == 1) {
            cout << "There is one tree.\n";
        } else {
            cout << "No trees.\n";
        }
        t++;
    }

    return 0;
}
