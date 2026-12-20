#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

pair<int,int> max_pair(pair<int,int> a,pair<int,int> b){
    pair<int,int> res;
    if(a.first < b.first) swap(a,b);
    res.first = a.first;
    res.second = max(a.second,b.first);
    return res;
}

void update_segment_tree_elements(int node ,int start,int end,int index,int buffer,vector<pair<int,int>>& segment_tree){
    if(index < start || index > end) return;
    if(start == end) {segment_tree[node] = {buffer,0}; return;}
    
    int mid = (start + end) /2;
    update_segment_tree_elements(node * 2,start,mid,index,buffer,segment_tree);
    update_segment_tree_elements(node * 2 + 1, mid + 1,end,index,buffer,segment_tree);
    segment_tree[node] = max_pair(segment_tree[node * 2] , segment_tree[node * 2 + 1]);
}

pair<int,int> get_elements_in_segment_tree(int node, int start, int end,int left,int right,vector<pair<int,int>>& segment_tree){
    if(right < start || end < left) return {0,0};
    if(left <= start && right >= end) return segment_tree[node];
    int mid = (start + end)/ 2;
    return max_pair(get_elements_in_segment_tree(node * 2, start, mid, left,right,segment_tree) , get_elements_in_segment_tree(node * 2 + 1,mid + 1,end,left,right,segment_tree));
}

int main(void){
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int n; cin>>n;
    vector<pair<int,int>>segment_tree(n*4);
    for(int i = 1;i<=n;i++){
        int a; cin>>a;
        update_segment_tree_elements(1,1,n,i,a,segment_tree);
    }
    int m; cin>>m;

    for(int i = 0;i<m;i++){
        int qur; cin>>qur;
        if(qur == 1){
            int l,r; cin>>l>>r;
            update_segment_tree_elements(1,1,n,l,r,segment_tree);
        }
        else{
            int l,r;cin>>l>>r;
            pair<int,int> res = get_elements_in_segment_tree(1,1,n,l,r,segment_tree);
            cout<<res.first + res.second<<"\n";
        }
    }

    return 0;
}