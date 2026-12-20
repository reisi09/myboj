#include <bits/stdc++.h>
using namespace std;

int main(void){
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int n; cin>>n;
    vector<double> x(n),y(n);
    for(int i = 0;i<n;i++) cin>>x[i]>>y[i];

    vector<double> best(n,1e18);
    vector<bool> used(n,false);
    best[0] = 0;
    double res = 0;
    for(int step = 0;step<n;step++){
        int cur = -1;
        for(int i = 0;i<n;i++){
            if(!used[i] && (cur == -1 || best[i] < best[cur])) cur = i;
        }
        used[cur] = true;
        res += best[cur];
        for(int i = 0;i<n;i++){
            if(used[i]) continue;
            best[i] = min(best[i],hypot(x[cur]-x[i],y[cur]-y[i]));
        }
    }
    cout<<fixed<<setprecision(2)<<res<<"\n";
    return 0;
}
