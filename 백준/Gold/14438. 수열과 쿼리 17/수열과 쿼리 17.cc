#include <iostream>
#include <vector>
#include <limits.h>
#include <algorithm>
using namespace std;

int n;
vector<long long> segtree(1010100 * 4);
vector<long long> num;

long long build(int node, int start, int end) {
    if(start == end){
        segtree[node] = num[start];
        return segtree[node];
    }
    int mid = (start + end) / 2;
    long long left = build(node * 2, start, mid);
    long long right = build(node * 2 + 1, mid + 1, end);
    segtree[node] = min(left, right);
    return segtree[node];
}

long long update(int node, int start, int end, int index, long long diff) {
    if(index < start || index > end)
        return segtree[node];
    if(start == end) {
        segtree[node] = diff;
        return segtree[node];
    }
    int mid = (start + end) / 2;
    long long left = update(node * 2, start, mid, index, diff);
    long long right = update(node * 2 + 1, mid + 1, end, index, diff);
    segtree[node] = min(left, right);
    return segtree[node];
}

long long find(int node, int start, int end, int left, int right) {
    if(right < start || left > end)
        return INT_MAX;
    if(left <= start && end <= right)
        return segtree[node];
    int mid = (start + end) / 2;
    long long l = find(node * 2, start, mid, left, right);
    long long r = find(node * 2 + 1, mid + 1, end, left, right);
    return min(l, r);
}

int main(void){
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    num.resize(n + 1);
    for(int i = 1; i <= n; i++){
        cin >> num[i];
    }
    build(1, 1, n);
    int m; 
    cin >> m;
    for(int i = 0; i < m; i++){
        int q, a, b; 
        cin >> q >> a >> b;
        if(q == 1){
            num[a] = b;
            update(1, 1, n, a, b);
        } else {
            cout << find(1, 1, n, a, b) << "\n";
        }
    }
    return 0;
}
