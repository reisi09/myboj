#include <bits/stdc++.h>
using namespace std;
vector<int>G[10010];
vector<int>degree(10010);
vector<int>cost(10010);
vector<int>res(10010);
int n;
void topologicalSort(){
    queue<int>q;
    for(int i = 1;i<=n;i++){
        if(!degree[i]){
            q.push(i); 
        }
        res[i] = cost[i];
    }
    while(!q.empty()){
        int cur = q.front();
        q.pop();
        for(int nxt : G[cur]){
            res[nxt] = max(res[nxt],res[cur] + cost[nxt]);
            if(--degree[nxt] == 0){
                q.push(nxt);
            }
        }
    }
}
int main(void){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>n;
    for(int i = 1;i<=n;i++){
        cin>>cost[i];
        int a;cin>>a;
        for(int j = 0;j<a;j++){
            int b;cin>>b;
            G[b].push_back(i);
            degree[i]++;
        }
    }
    topologicalSort();
    int ans = -1;
    for(int i = 1;i<=n;i++){
        ans = max(res[i],ans);
    }
    cout<<ans;
    return 0;
}
