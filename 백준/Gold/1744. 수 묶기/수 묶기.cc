#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;
bool com(pair<int,bool>&a,pair<int,bool>&b){
	return (a.first>b.first);
}
bool cmp(pair<int,bool>&a,pair<int,bool>&b){
	return (a.first<b.first);
}
int main(void){
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
	int n;
	cin>>n;
	vector<pair<int,bool> >v;
	vector<int>vec;
	for(int i = 0;i<n;i++){
		int tmp;
		cin>>tmp;
		v.push_back(pair<int,bool>(tmp,false));
	}
	sort(v.begin(),v.end(),com);
	for(int i = 0;i<n;i++){//+
		if(i+1 < v.size()&&v[i].first > 0&&v[i+1].first > 0&&!v[i].second&&!v[i+1].second){
			int tmp = max(v[i].first+v[i+1].first,v[i].first*v[i+1].first);
			vec.push_back(tmp);
			v[i].second = true;
			v[i+1].second = true;
		}
	}
	int lasinp = 0;
	sort(v.begin(),v.end(),cmp);
	for(int i = 0;i<n;i++){//-
		if(i+1 < v.size()&&v[i].first < 0&&v[i+1].first < 0&&!v[i].second&&!v[i+1].second){
			int tmp = max(v[i].first+v[i+1].first,v[i].first*v[i+1].first);
			vec.push_back(tmp);
			v[i].second = true;
			v[i+1].second = true;
		}
	}
	for(int i = 0;i<v.size();i++){ //zero
		if(v[i].first == 0){
			int temp = 0;
			while(v[temp].first < 0){
				if(!v[temp].second){
					v[temp].second = true;
					v[i].second =true;
					break;
				}
				else{
					temp++;
				}
			}
		}
	}
	long long int ans = 0;
	for(int i = 0;i<vec.size();i++){
		ans += vec[i];
	}
	for(int i = 0;i<v.size();i++){
		if(v[i].second == false){
			ans += v[i].first;
		}
	}
	cout<<ans;
	return 0;
}