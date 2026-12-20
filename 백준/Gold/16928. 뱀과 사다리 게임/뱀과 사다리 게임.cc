#include <bits/stdc++.h>
using namespace std;
vector<int>G[101];
int n,m;
vector<int>ck(101,0);
vector<bool>vis(101,false);
void BFS(int st){
    queue<int>q;
    q.push(st);
    while(!q.empty()){
        int cur = q.front();
        q.pop();
        for(int i = 1;i<=6;i++){
            int cx = cur + i;
            if(vis[cx]){
                continue;
            }
            else if(G[cx].size() == 1){
                if(vis[G[cx][0]]){
                    continue;
                }
            }
            if(cx > 100){
                continue;
            }
            if(G[cx].size() == 1){
                q.push(G[cx][0]);
                ck[G[cx][0]] = ck[cur] + 1;
                vis[G[cx][0]] = true;
            }
            else{
                q.push(cx);
                ck[cx] = ck[cur] + 1;
                vis[cx] = true;
            }
            
        }
    }
}
int main(void){
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>n>>m;
    for(int i = 0;i<n;i++){
        int a,b;cin>>a>>b;
        G[a].push_back(b);
    }
    for(int i = 0;i<m;i++){
        int a,b;cin>>a>>b;
        G[a].push_back(b);
    }
    BFS(1);
    cout<<ck[100]<<"\n";
    return 0;
}
