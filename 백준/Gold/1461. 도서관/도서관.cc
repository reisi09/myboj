#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
bool com(int a,int b){
	return a>b;
}
using namespace std;
int main(void){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
	vector<int>v;
	vector<int>vec;
	vector<int>ans;
	int n,k;
	cin>>n>>k;
	for(int i=0;i<n;i++){
		int inp;
		cin>>inp;
		if(inp < 0){
			vec.push_back(abs(inp));
		}
		else{
			v.push_back(abs(inp));
		}
	}
	long long int cnt = 0;
	sort(v.begin(),v.end(),com);
	sort(vec.begin(),vec.end(),com);
	for(int i = 0;i<v.size();i += k){
		ans.push_back(v[i]);
	}
	for(int i = 0;i<vec.size();i+=k){
		ans.push_back(vec[i]);
	}
	sort(ans.begin(),ans.end(),com);
	cnt += ans[0];
	for(int i = 1;i<ans.size();i++){
		cnt += ans[i]*2;
	}
	cout<<cnt;	
	return 0;	
}