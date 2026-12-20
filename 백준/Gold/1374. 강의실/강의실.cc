#include <bits/stdc++.h>
using namespace std;
vector<pair<int,int> >v;
priority_queue<int,vector<int>,greater<int>>q;
int main(void){
    ios_base::sync_with_stdio(false);
    int n;cin>>n;
    for(int i = 0;i<n;i++){
        int a,b,c;cin>>a>>b>>c;
        v.push_back({b,c});
    }
    sort(v.begin(),v.end());
    int ans = 1;
    q.push(v[0].second);
    for(int i = 1;i<v.size();i++){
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
    cout<<ans<<endl;
    return 0;
}
