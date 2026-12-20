#include <bits/stdc++.h>
#define INF 9876543210
using namespace std;
long long int dist[1001];
int n,m;
vector<pair<int,int>>G[1001];
void dijkstra(int st){
    dist[st] = 0;
    priority_queue<pair<int ,int > , vector<pair<int,int>> , greater<pair<int,int>> >q;
    q.push({0,st});
    while(!q.empty()){
        int cur = q.top().second;
        int cost = q.top().first;
        q.pop();
        if(cost > dist[cur]){continue;}
        for(pair<int,int>i : G[cur]){
            if(dist[i.first] > cost + i.second){
                dist[i.first] = cost + i.second;
                q.push({dist[i.first],i.first});
            }
        }
    }
}
int main(void){
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>n>>m;
    for(int i = 1;i<=m;i++){
        int a,b,c; cin>>a>>b>>c;
        G[a].push_back({b,c});
    }
    int v1,v2;
    cin>>v1>>v2;
    fill(dist,dist+1001,INF);
    dijkstra(v1);
    cout<<dist[v2];
    return 0;
}