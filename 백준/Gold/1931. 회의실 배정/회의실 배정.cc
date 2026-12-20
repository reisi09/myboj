#include <iostream>
#include <algorithm>
using namespace std;
typedef struct{
	unsigned int a;
	unsigned int b;
}p;
bool com(p&a,p&b){
	if(a.b < b.b){
		return true;
	}
	else if(a.b == b.b){
		return (a.a<b.a);
	}
	else{
		return false;
	}
}
int main(void){
	int n;
	cin>>n;
	p ar[100000];
	for(int i = 0;i<n;i++){
		cin>>ar[i].a>>ar[i].b;
	}
	sort(ar,ar+n,com);
	
	int cnt = 1;
	unsigned int tmp = ar[0].b; 
	for(int i = 1;i<n;i++){
		if(ar[i].a < tmp){
			continue;
		}
		else{
			tmp = ar[i].b;
			cnt++;
		}
	}	
	cout<<cnt;
	return 0;
}