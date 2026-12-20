#include <bits/stdc++.h>
#define INF 987654321
using namespace std;
int n,m;
vector<vector<pair<int,int>>>graph(101010);
int dist[101010] = { };
void dijkstra(){
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> q;
    dist[1] = 0;
    q.emplace(0,1); // cost, direction
    while(!q.empty()){
        int cur = q.top().second;
        int cost = q.top().first;
        q.pop();
        for(auto i : graph[cur]){
            if(dist[i.first] > i.second + cost){
                dist[i.first] = cost + i.second;
                q.emplace(dist[i.first] , i.first);
            }
        }
    }
}

int main(void){
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>n>>m;
    for(int i = 0;i<m;i++){
        int a,b,c;cin>>a>>b>>c;
        graph[a].emplace_back(b,c);
        graph[b].emplace_back(a,c);
    }
    fill(dist, dist + 101010, INF);
    dijkstra();
    cout<<dist[n];
    return 0;
}

