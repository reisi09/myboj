#include <bits/stdc++.h>
#define INF 987654321
using namespace std;

int main(void) {
    int n, m;
    cin >> n >> m;
    vector<vector<int>> dist(n + 1, vector<int>(n + 1, INF));
    
    for (int i = 1; i <= n; i++) {
        dist[i][i] = 0;
    }

    for (int i = 0; i < m; i++) {
        int a, b, c;
        cin >> a >> b >> c;
        dist[a][b] = min(dist[a][b],c);
    }

    for (int k = 1; k <= n; k++) {
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                if (dist[i][j] > dist[i][k] + dist[k][j]) {
                    dist[i][j] = dist[i][k] + dist[k][j];
                }
            }
        }
    }
    int ans = INF;
    for (int i = 1; i <= n; i++) {
        for (int j = i+1; j <= n; j++) {
            if(dist[i][j] == dist[j][i] == INF) continue;
            ans = min(ans,dist[i][j] + dist[j][i]);
        }
        
    }
    if(ans == INF){
        cout<<"-1";
    }
    else{
        cout<<ans;
    }
    return 0;
}
