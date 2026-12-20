#include <bits/stdc++.h>
using namespace std;
int n,m,res = 0;
queue<pair<int,int> >q;
int dx[4] = { 1, 0, -1, 0 };
int dy[4] = { 0, 1, 0 , -1 };
int field[1010][1010];
bool isinside(int x,int y){
    if(x >= 0&&x< m&&y>=0&&y<n){
        return true;
    }
    else {
        return false;
    }
}
void BFS(){
    while(!q.empty()){
        int y = q.front().first;
        int x = q.front().second;
        q.pop();
        for(int i = 0;i<4;i++){
            int cy = y + dy[i];
            int cx = x + dx[i];
            if(isinside(cx,cy)){
                if(field[cy][cx] == 0){
                    field[cy][cx] = field[y][x] +1;
                    q.push(pair<int,int>(cy,cx));
                }
            }
        }
    }
}

int main(void){
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>m>>n;
    for(int i = 0;i<n;i++){
        for(int j = 0;j<m;j++){
            cin>>field[i][j];
            if(field[i][j] == 1){
                q.push(pair<int,int>(i,j));
            }
        }
    }
    BFS();
    for(int i = 0;i<n;i++){
        for(int j = 0;j<m;j++){
            if(field[i][j] == 0){
                cout<<"-1";
                return 0;
            }
            if(res < field[i][j]){
                res = field[i][j];
            }
        }
    }
    cout<<res-1;
    return 0;
}