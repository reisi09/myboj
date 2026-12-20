#include <bits/stdc++.h>
using namespace std;
char field[101][101];
int n,m;
int cnt = 0;
bool vis[101][101] = {0,};
int dist[101][101] = {0,};
int dx[10] = {1,0,0,-1},dy[10] = {0,1,-1,0};
bool range(int y,int x){
    if(y >= 0&&y< n&&x>=0&&x<m){
        return true;
    }
    else{
        return false;
    }
}
int ans = 0;
int BFS(int y,int x){
    queue<pair<int,int> >q;
    q.push({y,x});
    vis[y][x] = true;
    dist[y][x] = 0;
    while(!q.empty()){
        int ny = q.front().first;
        int nx = q.front().second;
        q.pop();
        for(int i = 0;i<4;i++){
            int cx = nx + dx[i];
            int cy = ny + dy[i];
            if(range(cy,cx)){
                if(!vis[cy][cx]&&field[cy][cx] != 'W'){
                    vis[cy][cx] = true;
                    dist[cy][cx] = dist[ny][nx] + 1;
                    ans = max(ans,dist[cy][cx]);
                    q.push({cy,cx});
                }
            }
        }
    }
    return ans ;
}
int main(void){
    cin>>n>>m;
    for(int i = 0;i<n;i++){
        string s;cin>>s;
        for(int j = 0;j<s.size();j++){
            field[i][j] = s[j];
        }
    }
    for(int i = 0;i<n;i++){
        for(int j = 0;j<m;j++){
            if(field[i][j] == 'L'){
                int temp  = BFS(i,j);
                cnt = max(cnt,temp);
                memset(vis, false, sizeof(vis));
                memset(dist,0,sizeof(dist));
                ans = 0;
            }
        }
    }
    cout<<cnt<<"\n";
    return 0;
}
