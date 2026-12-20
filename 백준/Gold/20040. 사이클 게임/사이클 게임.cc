#include <iostream>
#include <vector>
using namespace std;
int n,m;
int par[1010101]  = {};
bool cycle[1001011] = {false,};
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
	cin>>n>>m;
	init();
	for(int i = 0;i<m;i++){
		int a,b; cin>>a>>b;
		int prev = find(a);
		int pres = find(b);
		if(pres == prev){
			cout<<i+1;
			return 0;
		}
		else if(cycle[pres] || cycle[prev]){
			cout<<i+1;
			return 0;
		}
		unite(a,b);
	}
	cout<<"0";
	return 0;
}