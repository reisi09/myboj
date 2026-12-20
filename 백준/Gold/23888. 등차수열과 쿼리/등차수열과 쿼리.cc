#include <iostream>
using namespace std;
int f(int a,int b){
	if(b ==0){
		return a;
	}
	else{
		return f(b,a%b);
	}
}
int main(void){
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cout.tie(NULL);
	long long int a,d,q;
	cin>>a>>d>>q;
	for(int i = 0;i<q;i++){
		int qur,l,r;
		cin>>qur>>l>>r;
		if(qur == 1){
			l--;
			long long int tmp = r*((2*a)+((r-1)*d))/2;
			long long int temp = l*((2*a)+((l-1)*d))/2;
			cout<<tmp-temp<<"\n"; 
		}
		else{
			if(l == r){
				cout<<a+(l-1)*d<<"\n";
			}
			else{
				cout<<f(a,a+d)<<"\n";
			}
		}
	}
	return 0;
}