#include <bits/stdc++.h>
using namespace std;

int main(void){
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int t; cin>>t;
    while(t--){
        int m; cin>>m;
        priority_queue<int> low;
        priority_queue<int,vector<int>,greater<int>> high;
        cout<<(m+1)/2<<"\n";
        for(int i = 1;i<=m;i++){
            int x; cin>>x;
            if(low.size() == high.size()) low.push(x);
            else high.push(x);
            if(!high.empty() && low.top() > high.top()){
                int a = low.top(), b = high.top();
                low.pop(); high.pop();
                low.push(b); high.push(a);
            }
            if(i%2 == 0) continue;
            cout<<low.top()<<(i%20 == 19 || i == m ? "\n" : " ");
        }
    }
    return 0;
}
