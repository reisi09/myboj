#include <bits/stdc++.h>
using namespace std;

vector<int>par(pow(10,5) + 1);

void init(int g){
    for(int i = 1;i<=g;i++){
        par[i] = i;
    }
}

int find(int x){
    if(par[x] == x) return x;
    return par[x] = find(par[x]);
}

void unite(int a, int b){
    a = find(a); b = find(b);
    if(a == b) return;
    par[a] = b;
}
int main(void){
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int g,p; cin>>g>>p;
    vector<int>v;
    for(int i = 0;i<p;i++){
        int a; cin>>a;
        v.emplace_back(a);
    }
    init(g);
    int res = 0;
    for(int i = 0;i<p;i++){
        if(find(v[i]) == 0) break;
        res++;
        unite(v[i],find(v[i])-1);
    }
    cout<<res<<"\n";
    
    return 0;
}
