#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;
vector <pair<int,int> >v;
bool com(pair<int,int>&a,pair<int,int>&b){
	return (a.first < b.first);
}
int main(void){
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);
	int n;
	cin>>n;
	for(int i = 0;i<n;i++){
		int tmp,temp;
		cin>>tmp>>temp;
		v.push_back(pair<int,int>(tmp,temp));
	}
	sort(v.begin(),v.end(),com);
	long long int len = 0;
	int st = v[0].first,ed = v[0].second;
	for(int i = 1;i<v.size();i++){
		int x = v[i].first,y = v[i].second;
		if(ed >= x){
			ed = max(ed,y);
		}
		else{
			len += abs(ed - st);
			st = x,ed = y;
		}
	}
	len += abs(ed - st);
	cout<<len;
	return 0;
}