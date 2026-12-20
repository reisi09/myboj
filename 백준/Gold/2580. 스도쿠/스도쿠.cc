#include <bits/stdc++.h>
using namespace std;
int borad[11][11] = {};
vector<pair<int,int> >task;
bool fin = false;
int cnt = 0;
bool check(pair<int,int>q){
    int sqx = q.first /3;
    int sqy = q.second / 3;
    for(int i = 0;i<9;i++){
        if(borad[q.first][i] == borad[q.first][q.second]&&i != q.second){return false;}
        if(borad[i][q.second] == borad[q.first][q.second]&& i !=  q.first){return false;}
    }
    //1자
    for(int i = 3*sqx;i<3*sqx+3;i++){
        for(int j = 3*sqy;j<3*sqy+3;j++){
            if(borad[i][j] == borad[q.first][q.second]){
                if(i != q.first&&j != q.second){
                    return false;
                }
            }
        }
    }
    //3by3
    return true;
}
void DFS(int n){
    if(cnt == n){
        for(int i = 0;i<9;i++){
            for(int j = 0;j<9;j++){
                cout<<borad[i][j]<<" ";
            }
            cout<<"\n";
        }
        fin =  true;
        return;
    }
    for(int j = 1;j<=9;j++){
        borad[task[n].first][task[n].second] = j;
        if(check(task[n])){
            DFS(n+1);
        }
        if(fin){
            return;
        }
    }
    borad[task[n].first][task[n].second] = 0;
    return;
}
int main(void){
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    pair<int,int>p;
    for(int i = 0;i<9;i++){
        for(int j = 0;j<9;j++){
            cin>>borad[i][j];
            if(borad[i][j]==0){
                cnt++;
                p.first = i;
                p.second = j;
                task.push_back(p);
            }
        }
    }
    DFS(0);
    return 0;
}
