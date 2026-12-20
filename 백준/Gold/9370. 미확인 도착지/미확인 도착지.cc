#include <bits/stdc++.h>
using namespace std;
using pii = pair<int,int>;

const int INF = 1e9;
int n;
vector<pii> graph[2020];

vector<int> dijkstra(int start){
    vector<int> dist(n+1,INF);
    priority_queue<pii,vector<pii>,greater<pii>> pq;
    dist[start] = 0; pq.push({0,start});
    while(!pq.empty()){
        auto [d,cur] = pq.top(); pq.pop();
        if(d > dist[cur]) continue;
        for(auto [nxt,cost] : graph[cur]){
            if(dist[nxt] <= d+cost) continue;
            dist[nxt] = d+cost;
            pq.push({dist[nxt],nxt});
        }
    }
    return dist;
}

int main(void){
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int tc; cin>>tc;
    while(tc--){
        int m,t; cin>>n>>m>>t;
        int s,g,h; cin>>s>>g>>h;
        for(int i = 1;i<=n;i++) graph[i].clear();
        int gh = 0;
        for(int i = 0;i<m;i++){
            int a,b,d; cin>>a>>b>>d;
            graph[a].push_back({b,d});
            graph[b].push_back({a,d});
            if((a == g && b == h) || (a == h && b == g)) gh = d;
        }
        vector<int> from_s = dijkstra(s), from_g = dijkstra(g), from_h = dijkstra(h);

        vector<int> ans;
        for(int i = 0;i<t;i++){
            int x; cin>>x;
            if(from_s[x] == INF) continue;
            int via_gh = from_s[g]+gh+from_h[x];
            int via_hg = from_s[h]+gh+from_g[x];
            if(from_s[x] == min(via_gh,via_hg)) ans.push_back(x);
        }
        sort(ans.begin(),ans.end());
        for(int x : ans) cout<<x<<" ";
        cout<<"\n";
    }
    return 0;
}
