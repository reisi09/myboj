#include <iostream>
#include <deque>
using namespace std;

struct node{
	int cur;
	int time;
};

int main(){
	int n,k;
	deque<node>dq;
	cin>>n>>k;
	
	int ans;
	dq.push_front({n,0});
	int visited[300005] = {0,};
	
	while(!dq.empty()){
		node tmp=dq.front();
		
		if (tmp.cur==k){
			ans=tmp.time;
			break;
		}
		
		dq.pop_front();
		visited[tmp.cur]++;
        
        if (tmp.cur*2<=200000 && !visited[tmp.cur*2]){
			visited[tmp.cur*2]++;
			dq.push_front({tmp.cur*2, tmp.time});
		}
		if (tmp.cur-1>=0 && !visited[tmp.cur-1]){
			visited[tmp.cur-1]++;
			dq.push_back({tmp.cur-1, tmp.time+1});
		}
		if (tmp.cur+1<=200000 && !visited[tmp.cur+1]){
			visited[tmp.cur+1]++;
			dq.push_back({tmp.cur+1, tmp.time+1});
		}
	}
	cout<<ans<<'\n';
}