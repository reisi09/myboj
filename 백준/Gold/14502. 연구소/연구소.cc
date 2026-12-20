#include <bits/stdc++.h>
using namespace std;
int dx[4] = {1, 0, -1, 0};
int dy[4] = {0, 1, 0, -1};
int n,m;
int board[8][8];
int tmp[8][8];
int ans;
void copyArray(int des[8][8],int src[8][8]){
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            des[i][j] = src[i][j];
        }
    }
}
void spreadVirus(){
    int spread[8][8];
    copyArray(spread,tmp);
    queue<pair<int,int> > q;
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            if(spread[i][j]==2) q.push({i,j});
        }
    }
    while(!q.empty()){
        auto cur = q.front(); q.pop();
        for(int dir=0;dir<4;dir++){
            int nx = cur.first + dx[dir];
            int ny = cur.second + dy[dir];
            if(nx<0||ny<0||nx>=n||ny>=m) continue;
            if(spread[nx][ny]==0){
                spread[nx][ny] = 2;
                q.push({nx,ny});
            }
        }
    }

    int cnt = 0;
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            if(spread[i][j]==0) cnt++;
        }
    }
    ans = max(ans,cnt);
}
void wall(int cur){
    if(cur == 3){
        spreadVirus();
        return;
    }
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            if(tmp[i][j]==0){
                tmp[i][j] = 1;
                wall(cur+1);
                tmp[i][j] = 0;
            }
        }
    }
}
int main(void){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            cin >> board[i][j];
        }
    }
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            if(board[i][j]==0){
                copyArray(tmp,board);
                tmp[i][j] = 1;
                wall(1);
                tmp[i][j] = 0;
            }
        }
    }
    cout << ans<<"\n";
    return 0;
}

