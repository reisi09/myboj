#include<bits/stdc++.h>
using namespace std;
using ll = long long;

int n,m;
int par[1010101];

void init() {
    for(int i=1; i<=n; i++) par[i] = i;
}

int find(int x) {
    if(par[x]==x) return x;
    return par[x] = find(par[x]);
}

void unite(int x, int y) {
    x = find(x); y = find(y);
    if(x==y) return ;
    par[x] = y;
}

int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    cin >> n >> m;
    init();
    for(int i=0; i<m; i++) {
        int a,b,c; cin >> a >> b >> c;
        if(a==0) unite(b,c);
        else {
            if(find(b)==find(c)) cout << "YES\n";
            else cout << "NO\n";
        }
    }
}