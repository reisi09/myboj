#include <bits/stdc++.h>
using namespace std;

void make_segment_tree(int node, int start, int end, vector<long long>& segment_tree, vector<long long>& list) {
    if (start == end) {
        segment_tree[node] = list[start];
        return;
    }
    int mid = (start + end) / 2;
    make_segment_tree(node * 2, start, mid, segment_tree, list);
    make_segment_tree(node * 2 + 1, mid + 1, end, segment_tree, list);
    segment_tree[node] = segment_tree[node * 2] ^ segment_tree[node * 2 + 1];
}

void handle_lazy_propagation_of_segment_tree(int node, int start, int end, vector<long long>& segment_tree, vector<long long>& lazy) {
    if (lazy[node] != 0) {
        if ((end - start + 1) % 2 == 1) {
            segment_tree[node] ^= lazy[node];
        }
        if (start != end) {
            lazy[node * 2] ^= lazy[node];
            lazy[node * 2 + 1] ^= lazy[node];
        }
        lazy[node] = 0;
    }
}

void update_segment_tree_elements(int node, int start, int end, int left, int right, long long buffer, vector<long long>& segment_tree, vector<long long>& lazy) {
    handle_lazy_propagation_of_segment_tree(node, start, end, segment_tree, lazy);
    if (start > right || left > end) return;
    if (start >= left && end <= right) {
        lazy[node] ^= buffer;
        handle_lazy_propagation_of_segment_tree(node, start, end, segment_tree, lazy);
        return;
    }
    int mid = (start + end) / 2;
    update_segment_tree_elements(node * 2, start, mid, left, right, buffer, segment_tree, lazy);
    update_segment_tree_elements(node * 2 + 1, mid + 1, end, left, right, buffer, segment_tree, lazy);
    segment_tree[node] = segment_tree[node * 2] ^ segment_tree[node * 2 + 1];
}

long long count_segment_tree_elements(int node, int start, int end, int left, int right, vector<long long>& segment_tree, vector<long long>& lazy) {
    handle_lazy_propagation_of_segment_tree(node, start, end, segment_tree, lazy);
    if (left > end || right < start) return 0;
    if (left <= start && end <= right) return segment_tree[node];
    int mid = (start + end) / 2;
    return count_segment_tree_elements(node * 2, start, mid, left, right, segment_tree, lazy) ^ 
           count_segment_tree_elements(node * 2 + 1, mid + 1, end, left, right, segment_tree, lazy);
}

int main(void) {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<long long> segment_tree(n * 4, 0);
    vector<long long> lazy(n * 4, 0);
    vector<long long> list(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        int a;
        cin >> a;
        list[i] = a;
    }
    make_segment_tree(1, 1, n, segment_tree, list);
    int m;
    cin >> m;
    for (int i = 0; i < m; i++) {
        int query_identifier;
        cin >> query_identifier;
        if (query_identifier == 1) {
            long long a, b, c;
            cin >> a >> b >> c;
            update_segment_tree_elements(1, 1, n, a + 1, b + 1, c, segment_tree, lazy);
        } else if (query_identifier == 2) {
            long long a, b;
            cin >> a >> b;
            cout << count_segment_tree_elements(1, 1, n, a + 1, b + 1, segment_tree, lazy) << "\n";
        }
    }
    return 0;
}
