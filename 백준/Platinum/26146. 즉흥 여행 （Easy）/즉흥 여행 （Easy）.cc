#include <iostream>
#include <queue>
#include <vector>
#include <cmath>
#include <algorithm>
#include <stack>

using namespace std;

void DFS(int x, vector<bool>& vis, vector<vector<int>>& graph, stack<int>& st) {
    vis[x] = true;
    for (int i : graph[x]) {
        if (!vis[i]) {
            DFS(i, vis, graph, st);
        }
    }
    st.push(x);
}

void DFS_rev(int x, vector<bool>& vis, vector<vector<int>>& graph_rev, vector<vector<int>>& cycle, int id) {
    vis[x] = true;
    cycle[id].emplace_back(x);
    for (int i : graph_rev[x]) {
        if (!vis[i]) {
            DFS_rev(i, vis, graph_rev, cycle, id);
        }
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    
	vector<vector<int>> graph(201010);
	vector<vector<int>> graph_rev(201010);
	vector<bool> vis(201010, false); 
	vector<vector<int>> cycle(201010);
        int id = 0, cnt = 0;
	stack<int> st;
	
	int v, e;
	cin >> v >> e;
	for (int i = 0; i < e; i++) {
		int a, b;
		cin >> a >> b;
		graph[a].push_back(b);
		graph_rev[b].push_back(a);
	}
	
	for (int i = 1; i <= v; i++) {
		if (!vis[i]) {
			DFS(i, vis, graph, st);
		}
	}
	// first DFS
	
	fill(vis.begin(), vis.end(), false); 
	
	while (!st.empty()) {
		int cur = st.top();
		st.pop();
		if (!vis[cur]) {
			DFS_rev(cur, vis, graph_rev, cycle, id);
			id++;
		}
	}
	// second DFS
	
	if(id == 1){
		cout<<"Yes";
	}
	else{
		cout<<"No";
	}
	

    return 0;
}
