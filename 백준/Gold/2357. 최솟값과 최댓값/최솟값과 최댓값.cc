#include <iostream>
#include <vector>
#include <limits.h>
using namespace std;

pair<long long,long long> make_segment_tree(int node, int start,int end,vector<pair<long long ,long long>>& segment_tree,vector<long long>&  list){
	if(start == end) return segment_tree[node] = { list[start], list[start] };

	int mid = (start + end) /2;
	pair<long long,long long> left_res = make_segment_tree(node * 2,start , mid,segment_tree,list);
	pair<long long,long long> right_res = make_segment_tree(node *2 + 1, mid+1,end,segment_tree,list);
	
	long long minimun_value = min(left_res.first,right_res.first);
	long long maximum_value = max(left_res.second, right_res.second);

	return segment_tree[node] = {minimun_value , maximum_value};
}

pair<long long,long long> find_selected_section_sum_in_segment_tree(int node,int start,int end,int start_range,int end_range,vector<pair<long long,long long>>& segment_tree,vector<long long>& list ){
	if(start > end_range || end < start_range) return {INT_MAX,0};
	if(start_range <= start && end <= end_range) return segment_tree[node];

	int mid = (start + end) / 2;
	pair<long long,long long> left_res = find_selected_section_sum_in_segment_tree(node * 2,start,mid,start_range,end_range,segment_tree,list);
	pair<long long,long long> right_res = find_selected_section_sum_in_segment_tree(node * 2 + 1,mid + 1,end,start_range,end_range,segment_tree,list);

	long long minimun_value = min(left_res.first,right_res.first);
	long long maximum_value = max(left_res.second, right_res.second);

	return {minimun_value,maximum_value};
}

int main(void){
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);
	int n,m;cin>>n>>m;
	vector<pair<long long,long long>>segment_tree(n*4);
	vector<long long>list(n+1);
	for(int i = 1;i<=n;i++){
		cin>>list[i];
	}
	make_segment_tree(1,1,n,segment_tree,list);
	for(int i = 0;i<m;i++){
		int a,b;cin>>a>>b;
		pair<long long,long long>result = find_selected_section_sum_in_segment_tree(1,1,n,a,b,segment_tree,list);
		cout<<result.first<<" "<<result.second<<"\n";
	}

	return 0;
}