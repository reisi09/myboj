#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
int alp[30];
using namespace std;
bool com(int a,int b){
	return a>b;
}
int main(void){
	int n;cin>>n;
	long long int cnt = 0;
	vector<string>v;
	for(int i = 0;i<n;i++){
		string s;cin>>s;int cal = 1;v.push_back(s);
		for(int k = s.size()-1;k>=0;k--){
			alp[v[i][k]-'A'] += cal;
			cal *=10;
		}
	}
	sort(alp,alp+26,com);
	for(int i = 0;i<10;i++){
		cnt += alp[i]*(9-i);
	}
	cout<<cnt;
	return 0;
}