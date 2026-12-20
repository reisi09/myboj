#include <bits/stdc++.h>
using namespace std;
priority_queue<int,vector<int>,greater<int>>q;
int n;
vector<pair<int,int>>v;
int main(void){
    cin>>n;
    for(int i = 0;i<n;i++){
        int a,b;cin>>a>>b;
        v.push_back({a,b});
    }
    int ans = 1;
    sort(v.begin(),v.end());
    q.push(v[0].second);
    for(int i = 1;i<n;i++){
        int last = v[i].second;
        int fir = v[i].first;
        if(q.top() > fir){
            ans++;
        }
        else{
            q.pop();
        }
        q.push(last);
    }
    cout<<ans<<"\n";
    return 0;
}
