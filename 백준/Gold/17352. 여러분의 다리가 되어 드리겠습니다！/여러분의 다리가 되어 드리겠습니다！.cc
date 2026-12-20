#include <iostream>
#include <vector>
using namespace std;
int n,m;
int par[1010101] = {};
void init(){
	for(int i = 1;i<=n;i++){
		par[i] = i;
	}
}

int find(int x){
	if(par[x] == x) return x;
	return par[x] = find(par[x]);
}

void unite(int a,int b){
	a = find(a); b = find(b);
	if(a == b) return;
	par[a] = b;
}

int main(void){
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);
	cin>>n;
	init();
	for(int i = 0;i < n - 2;i++){
		int a,b; cin>>a>>b;
		unite(a,b);
	}
	int v1;
	v1 = find(1);
	for(int i = 2;i<=n;i++){
		if(find(i) != v1){
			cout<<"1 "<<i;
			break;
		}
	}
	return 0;
}