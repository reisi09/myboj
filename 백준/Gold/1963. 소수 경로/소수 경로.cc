#include <bits/stdc++.h>
using namespace std;

bool not_prime[10000];

int main(void){
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    for(int i = 2;i*i<10000;i++){
        if(not_prime[i]) continue;
        for(int j = i*i;j<10000;j+=i) not_prime[j] = true;
    }
    int t; cin>>t;
    while(t--){
        int a,b; cin>>a>>b;
        vector<int> dist(10000,-1);
        queue<int> q;
        dist[a] = 0; q.push(a);
        while(!q.empty()){
            int cur = q.front(); q.pop();
            if(cur == b) break;
            for(int pos = 1;pos<10000;pos*=10){
                int digit = cur/pos%10;
                for(int d = 0;d<10;d++){
                    int nxt = cur+(d-digit)*pos;
                    if(nxt < 1000 || not_prime[nxt] || dist[nxt] != -1) continue;
                    dist[nxt] = dist[cur]+1;
                    q.push(nxt);
                }
            }
        }
        if(dist[b] == -1) cout<<"Impossible\n";
        else cout<<dist[b]<<"\n";
    }
    return 0;
}
