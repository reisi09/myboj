#include <bits/stdc++.h>
using namespace std;
int n,m;
int par[10101101];

void init(){
    for(int i = 0;i<n;i++){
        par[i] = i;
    }
}

int find(int x){
    if(par[x] ==x ) return x;
    return par[x] = find(par[x]);
}

void unite(int a,int b){
    a = find(a); b = find(b);
    if(a == b) return;
    par[a] = b;
}

int main(void){
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);cout.tie(nullptr);
    int t;cin>>t;
    for(int y = 1;y<=t;y++){
        cin>>n>>m;
        cout<<"Scenario "<<y<<":\n";
        init();
        for(int i = 0;i<m;i++){
            int a,b;cin>>a>>b;
            unite(a,b);
        }
        int q;cin>>q;
        for(int i = 0;i<q;i++){
            int a,b;cin>>a>>b;
            if(find(a) == find(b)){
                cout<<"1\n";
            }
            else{
                cout<<"0\n";
            }
        }
        cout<<"\n";
    }
    
    return 0;
}
