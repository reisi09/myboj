#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;
int main(void){
	vector<long long>v;vector<long long>vec;
	int n,m;cin>>n>>m;
	for(int i = 0;i<n;i++){
		int temp;cin>>temp;
		v.push_back(temp);
	}
	sort(v.begin(),v.end());
	for(int i = 0;i<v.size()-1;i++){
		vec.push_back(v[i +1] - v[i]);
	}
	long long cnt = 0;
	sort(vec.begin(),vec.end());
	for(int i = 0;i<vec.size() - (m-1);i++){
		cnt += vec[i];
	}
	cout<<cnt;
	return 0;
}