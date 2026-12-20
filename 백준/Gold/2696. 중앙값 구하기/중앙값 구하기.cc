#include <bits/stdc++.h>
using namespace std;

int pq_element(priority_queue<int>& pq){
    int ret;
    priority_queue<int>temp;
    temp = pq;
    int len = (temp.size()/2);
    for(int i = 0;i<len;i++){
        temp.pop();
    }
    ret = temp.top();
    
    return ret;
}

int main(void){
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int t; cin>>t;
    
    for(int i = 0;i<t;i++){
        priority_queue<int>pq;
        int a; cin>>a;
        vector<int>element;
        for(int j = 0;j<a;j++){
            int d; cin>>d;
            element.emplace_back(d);
        }   
        //pq push
        int len = element.size();
        vector<int>ans;
        for(int j = 1;j<= len;j++){
            pq.push(element[j-1]);
            if(j%2==1){
                ans.emplace_back(pq_element(pq));   
            }
        }
        cout<<ans.size()<<"\n";
        len = ans.size();
        for(int j = 0;j<len;j++){
            cout<<ans[j]<<" ";
        }
        cout<<"\n";
    }
    
    
    return  0;
}