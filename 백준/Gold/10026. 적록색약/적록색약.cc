#include <bits/stdc++.h>
using namespace std;
int n;
int field[101][101] = {};
bool vis[101][101];
int ans = 0;
int dx[10] = { 1,-1,0,0 };
int dy[10] = { 0,0,1,-1 };
int area = 0;
bool outoforder(int x,int y){
    if(x >=0 && x<n&&y>=0&&y<n){
        return true;
    }
    else{
        return false;
    }
}
void DFS(int y,int x){
    vis[y][x] = true;
    for(int i = 0;i<4;i++){
        int cx = x + dx[i];
        int cy = y + dy[i];
        if(outoforder(cx, cy)&&field[y][x] == field[cy][cx]&&!vis[cy][cx]){
            DFS(cy, cx);
        }
    }
}
int main(void){
    cin>>n;
    for(int i = 0;i<n;i++){
        string s;cin>>s;
        for(int j = 0;j<n;j++){
            field[i][j] = s[j];
        }
    }
    for(int i = 0;i<n;i++){
        for(int j = 0;j<n;j++){
            if(!vis[i][j]){
                DFS(i,j);
                area++;
            }
        }
    }
    cout<<area<<" ";
    area = 0;
    memset(vis,0,sizeof(vis));
    for(int i = 0;i<n;i++){
        for(int j = 0;j<n;j++){
            if(field[i][j] == 'G'){
                field[i][j] = 'R';
            }
        }
    }
    for(int i = 0;i<n;i++){
        for(int j = 0;j<n;j++){
            if(!vis[i][j]){
                DFS(i,j);
                area++;
            }
        }
    }
    cout<<area<<"\n";
    return 0;
}
