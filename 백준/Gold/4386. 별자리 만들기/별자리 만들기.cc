#include <bits/stdc++.h>
using namespace std;

struct node {
    int vertex;
    double x;
    double y;
};

struct vertex {
    int curNode;
    int linkedNode;
};

int par[123];

void init() {
    for (int i = 0; i < 123; i++) {
        par[i] = i;
    }
}

int find(int x) {
    if (par[x] == x) return x;
    return par[x] = find(par[x]);
}

void unite(int a, int b) {
    a = find(a);
    b = find(b);
    if (a == b) return;
    par[a] = b;
}

bool cmp(const pair<vertex,double>& a, const pair<vertex,double>& b) {
    return a.second < b.second;
}

int main(void) {
    int n; 
    cin >> n;
    init();

    vector<pair<double,double>> v;
    for (int i = 0; i < n; i++) {
        double a, b; 
        cin >> a >> b;
        v.emplace_back(a, b);
    } 

    vector<node> graph(n);
    for (int i = 0; i < n; i++) {
        graph[i].vertex = i;
        graph[i].x = v[i].first;
        graph[i].y = v[i].second;
    }
    
    vector<pair<vertex,double>> list;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {  // i<j 로 중복 방지
            vertex temp = {i, j};
            double dist = sqrt(pow(graph[i].x - graph[j].x, 2) + pow(graph[i].y - graph[j].y, 2));
            list.push_back({temp, dist});
        }
    }

    sort(list.begin(), list.end(), cmp);
    
    double res = 0;
    for (auto &it : list) {
        vertex temp = it.first;
        double cost = it.second;
        if (find(temp.curNode) == find(temp.linkedNode)) continue;
        unite(temp.curNode, temp.linkedNode);
        res += cost;
    }
    
    cout << fixed << setprecision(2) << res << "\n";
    return 0;
}
