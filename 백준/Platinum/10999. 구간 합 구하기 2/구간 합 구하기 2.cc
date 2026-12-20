#include <bits/stdc++.h>
using namespace std;

long long build_segment_tree(int node, int start, int end, vector<long long>& segment_tree, vector<long long>& list) {
    if (start == end) {
        segment_tree[node] = list[start];
        return segment_tree[node];
    } else {
        int mid = (start + end) / 2;
        long long left_res = build_segment_tree(node * 2, start, mid, segment_tree, list);
        long long right_res = build_segment_tree(node * 2 + 1, mid + 1, end, segment_tree, list);
        segment_tree[node] = left_res + right_res;
        return segment_tree[node];
    }
}

void handle_lazy_propagation(int node, int start, int end, vector<long long>& segment_tree, vector<long long>& lazy) {
    if (lazy[node] != 0) {
        segment_tree[node] += (end - start + 1) * lazy[node];
        if (start != end) {
            lazy[node * 2] += lazy[node];
            lazy[node * 2 + 1] += lazy[node];
        }
        lazy[node] = 0;
    }
}

void update_elements_in_segment_tree(int node, int start, int end, int left, int right, long long buffer, vector<long long>& segment_tree, vector<long long>& lazy) {
    handle_lazy_propagation(node, start, end, segment_tree, lazy);
    if (right < start || left > end) return;
    if (left <= start && end <= right) {
        segment_tree[node] += (end - start + 1) * buffer;
        if (start != end) {
            lazy[node * 2] += buffer;
            lazy[node * 2 + 1] += buffer;
        }
        return;
    }
    int mid = (start + end) / 2;
    update_elements_in_segment_tree(node * 2, start, mid, left, right, buffer, segment_tree, lazy);
    update_elements_in_segment_tree(node * 2 + 1, mid + 1, end, left, right, buffer, segment_tree, lazy);
    segment_tree[node] = segment_tree[node * 2] + segment_tree[node * 2 + 1];
}

long long count_elements_in_segment_tree(int node, int start, int end, int left, int right, vector<long long>& segment_tree, vector<long long>& lazy) {
    handle_lazy_propagation(node, start, end, segment_tree, lazy);
    if (right < start || left > end) return 0;
    if (left <= start && end <= right) return segment_tree[node];
    int mid = (start + end) / 2;
    return count_elements_in_segment_tree(node * 2, start, mid, left, right, segment_tree, lazy) +
           count_elements_in_segment_tree(node * 2 + 1, mid + 1, end, left, right, segment_tree, lazy);
}

int main(void) {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, k;
    cin >> n >> m >> k;
    vector<long long> segment_tree(n * 4);
    vector<long long> lazy(n * 4, 0);  
    vector<long long> list(n + 1);
    for (int i = 1; i <= n; i++) {
        cin >> list[i];
    }
    build_segment_tree(1, 1, n, segment_tree, list);
    for (int i = 0; i < m + k; i++) {
        int query;
        cin >> query;
        if (query == 1) {
            int a, b;
            long long c;
            cin >> a >> b >> c;
            update_elements_in_segment_tree(1, 1, n, a, b, c, segment_tree, lazy);
        } else {
            int a, b;
            cin >> a >> b;
            cout << count_elements_in_segment_tree(1, 1, n, a, b, segment_tree, lazy) << "\n";
        }
    }

    return 0;
}
