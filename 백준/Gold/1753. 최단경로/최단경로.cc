#include <bits/stdc++.h>
using namespace std;
#define INF 1234567890

int n,m,k;
int dist[20202];
vector<pair<int,int>> G[20202];

void dijkstra() {
    priority_queue<pair<int,int>> pq;
    dist[k] = 0;
    pq.emplace(0,k);
    while(!pq.empty()) {
        int cur = pq.top().second;
        int cost = -pq.top().first;
        pq.pop();
        for(pair<int,int> nxt: G[cur]) {
            if(dist[nxt.first] > cost+nxt.second) {
                dist[nxt.first] = cost+nxt.second;
                pq.emplace(-dist[nxt.first], nxt.first);
            }
        }
    }
}

int main(void){
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    cin >> n >> m >> k;
    for(int i=0; i<m; i++) {
        int u,v,w; cin >> u >> v >> w;
        G[u].emplace_back(v,w);
    }
    fill(dist,dist+20001,INF);
    dijkstra();
    for(int i=1; i<=n; i++) {
        if(dist[i]==INF) cout << "INF\n";
        else cout << dist[i] << '\n';
    }
}
