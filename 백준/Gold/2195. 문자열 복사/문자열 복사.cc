#include <iostream>
#include <string>
using namespace std;
int main(void){
	string s,p;cin>>s>>p;int cnt = 0;
	for(int i = 0;i<p.size();i++){
		int l = i;
		string temp;temp += p[i];
		while(true){
			if(s.find(temp) != string::npos&&l < p.size()){
				l++;
				temp += p[l];
			}
			else{
				break;
			}
		}
		i+=temp.size()-2;
		cnt++;
	}
	cout<<cnt;
	return 0;
}