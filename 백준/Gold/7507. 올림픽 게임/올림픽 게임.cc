#include <iostream>
#include <algorithm>
using namespace std;

typedef struct{
	int d;
	int s;
	int e;
}p;
p a[50000];
bool com(p&a,p&b){
	if(a.d < b.d){
		return true;
	}
	else if(a.d == b.d){
		if(a.e == b.e){
			return (a.s < b.s);
		}
		else{
			return (a.e < b.e);
		}
	}
	else{
		return false;
	}
}
int main(void){
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cout.tie(NULL);
	int n,cnt = 0;
	cin>>n;
	for(int r = 1;r<=n;r++){
		int u;
		cin>>u;
		for(int o = 0;o<u;o++){
			cin>>a[o].d>>a[o].s>>a[o].e;
		}
		sort(a,a+u,com);
		int dcount = 1;
		int day = a[u-1].d;
		while(1){
			if(day < dcount){
				break;
			}
			int tmp = -1;
			for(int i = 0;i<u;i++){
				
				if(a[i].d == dcount){
					if(tmp == -1){
						cnt++;
						tmp = a[i].e;
					}
					else{
						if(a[i].s >= tmp){
							cnt++;
							tmp = a[i].e;
						}
					}
				}
				else if(a[i].d > dcount){
					break;
				}
			}
			dcount++;
		}
		cout<<"Scenario #"<<r<<":\n"<<cnt<<"\n\n";
		cnt = 0;
	}
	return 0;
}