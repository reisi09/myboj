#include <bits/stdc++.h>
#define INF 9876543210
using namespace std;
long long int dist[510] = {};
vector<pair<int,pair<int,int>>>G;
int n,m;
bool infcycle = false;
void bellmanford(){
    dist[1] = 0;
    for(int i = 1;i<=n-1;i++){
        for(int j = 0;j<G.size();j++){
            int pre = G[j].second.first;
            int goal = G[j].second.second;
            int cost = G[j].first;
            
            if(dist[pre] == INF) continue;
            if(dist[goal] > dist[pre] + cost) dist[goal] = dist[pre] + cost;
        }
    }
    for(int i = 0;i<G.size();i++){
        int pre = G[i].second.first;
        int goal = G[i].second.second;
        int cost = G[i].first;
        if(dist[pre] == INF) {continue;}
        if(dist[goal] > dist[pre] + cost){
            infcycle = true;
            return;
        }
    }
}
int main(void){
    fill(dist,dist+510,INF);
    cin>>n>>m;
    for(int i = 0;i<m;i++){
        int a,b,c; cin>>a>>b>>c;
        G.push_back({c,{a,b}});
    }
    bellmanford();
    if(infcycle){cout<<"-1\n";return 0;}
    for(int i = 2;i<=n;i++){
        if(dist[i] == INF){
            cout<<"-1\n";
            
        }
        else cout<<dist[i]<<"\n";
    }

    return 0;
} 