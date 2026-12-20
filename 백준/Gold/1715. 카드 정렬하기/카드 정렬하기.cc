#include <bits/stdc++.h>
using namespace std;
int main(void){
    vector<int>v;
    long long cnt = 0;
    priority_queue<int,vector<int>,greater<int> >q;
    int n;cin>>n;
    for(int i = 0;i<n;i++){
        int a;cin>>a;
        q.push(a);
    }
    long long ans = 0;
    int sta = 0;
    while (q.size() > 1) {
        int cur = q.top();q.pop();
        int cur2 = q.top();q.pop();
        cnt += cur + cur2;
        q.push(cur+cur2);
    }
    cout<<cnt;
}
