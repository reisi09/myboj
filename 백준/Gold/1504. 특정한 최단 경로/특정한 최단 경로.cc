#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

#define INF 987654321

int n, m;
vector<pair<int, int>> G[1001];
int v1, v2;
int dist[1001];

void dijkstra(int st) {
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> q;
    fill(dist, dist + 1001, INF);  // 초기화 위치 수정
    dist[st] = 0;
    q.emplace(0, st);

    while (!q.empty()) {
        int cur = q.top().second;
        int cost = q.top().first;
        q.pop();

        if (cost > dist[cur]) continue;

        for (pair<int, int> i : G[cur]) {
            if (dist[i.first] > cost + i.second) {
                dist[i.first] = cost + i.second;
                q.emplace(dist[i.first], i.first);
            }
        }
    }
}

int main(void) {
    cin >> n >> m;

    for (int i = 0; i < m; i++) {
        int a, b, c;
        cin >> a >> b >> c;
        G[a].push_back({b, c});
        G[b].push_back({a, c});
    }

    cin >> v1 >> v2;

    // 1 -> v1 -> v2 -> n 경로
    dijkstra(1);
    int Rot1 = dist[v1];
    if (Rot1 != INF) {
        dijkstra(v1);
        Rot1 += dist[v2];
        if (Rot1 != INF) {
            dijkstra(v2);
            Rot1 += dist[n];
        }
    }

    // 1 -> v2 -> v1 -> n 경로
    dijkstra(1);
    int Rot2 = dist[v2];
    if (Rot2 != INF) {
        dijkstra(v2);
        Rot2 += dist[v1];
        if (Rot2 != INF) {
            dijkstra(v1);
            Rot2 += dist[n];
        }
    }

    // 결과 계산
    long long ans = min(Rot1, Rot2);
    if (ans >= INF) {
        ans = -1;
    }

    cout << ans;
    return 0;
}
