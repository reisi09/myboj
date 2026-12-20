#include <bits/stdc++.h>
using namespace std;

int INF = INT_MAX;

vector<int> dijkstra(int start, const vector<vector<pair<int,int>>>& graph) {
    int n = graph.size();
    vector<int> dist(n, INF);
    dist[start] = 0;

    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
    pq.emplace(0, start);

    while(!pq.empty()) {
        int cost = pq.top().first;
        int cur = pq.top().second;
        pq.pop();

        if(dist[cur] < cost) continue;

        for(auto& nxt : graph[cur]) {
            int nextNode = nxt.first;
            int nextCost = nxt.second;
            if(dist[nextNode] > cost + nextCost) {
                dist[nextNode] = cost + nextCost;
                pq.emplace(dist[nextNode], nextNode);
            }
        }
    }

    return dist;
}

int main(void) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T; cin >> T;
    while(T--) {
        int n, m, t;
        cin >> n >> m >> t;

        int s, g, h;
        cin >> s >> g >> h;

        vector<vector<pair<int,int>>> graph(n+1);
        int w_gh = 0;

        for(int i = 0; i < m; i++) {
            int a, b, d;
            cin >> a >> b >> d;
            graph[a].emplace_back(b, d);
            graph[b].emplace_back(a, d);
            if((a == g && b == h) || (a == h && b == g)) {
                w_gh = d; 
            }
        }

        vector<int> cand(t);
        for(int i = 0; i < t; i++) cin >> cand[i];

        vector<int> dist_s = dijkstra(s, graph);
        vector<int> dist_g = dijkstra(g, graph);
        vector<int> dist_h = dijkstra(h, graph);

        vector<int> answer;
        for(int x : cand) {
     
            if(dist_s[g] + w_gh + dist_h[x] == dist_s[x] || 
               dist_s[h] + w_gh + dist_g[x] == dist_s[x]) {
                answer.push_back(x);
            }
        }

        sort(answer.begin(), answer.end());
        for(int x : answer) cout << x << " ";
        cout << "\n";
    }

    return 0;
}
