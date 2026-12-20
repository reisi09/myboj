#include <bits/stdc++.h>
using namespace std;

void update(int node, int start, int end, int index, int buf, vector<int>& segtree) {
    if (index < start || index > end) return;

    if (start == end) { 
        segtree[node] += buf; 
        return; 
    }

    int mid = (start + end) / 2;
    update(node * 2, start, mid, index, buf, segtree);
    update(node * 2 + 1, mid + 1, end, index, buf, segtree);

    segtree[node] = segtree[node * 2] + segtree[node * 2 + 1]; 
}

int find(int node, int start, int end, int index, vector<int>& segtree) {
    if (start == end) return start; 

    int mid = (start + end) / 2;
    
    if (index <= segtree[node * 2]) { 
        return find(node * 2, start, mid, index, segtree);
    } else { 
        return find(node * 2 + 1, mid + 1, end, index - segtree[node * 2], segtree);
    }
}

int main(void) {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    
    vector<int> segtree(4 * 1000000); 

    for (int i = 0; i < n; i++) {
        int a, b, c;
        cin >> a;

        if (a == 1) {
            cin >> b;
            int result = find(1, 1, 1000000, b, segtree); 
            cout << result << "\n";
            update(1, 1, 1000000, result, -1, segtree);
        } else {
            cin >> b >> c;
            update(1, 1, 1000000, b, c, segtree);
        }
    }

    return 0;
}
