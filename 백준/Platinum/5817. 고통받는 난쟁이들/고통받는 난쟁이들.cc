#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

using pii = pair<int, int>;

const int MAX = 200000 + 1;
const int INF = 987654321;

vector<pii> tree;

pii query(int left, int right, int node, int nodeLeft, int nodeRight) {
    if (nodeRight < left || right < nodeLeft)
        return {INF, -1}; // Identity element
    if (left <= nodeLeft && nodeRight <= right)
        return tree[node];

    int mid = (nodeLeft + nodeRight) / 2;
    pii leftResult = query(left, right, node * 2, nodeLeft, mid);
    pii rightResult = query(left, right, node * 2 + 1, mid + 1, nodeRight);
    return {min(leftResult.first, rightResult.first), max(leftResult.second, rightResult.second)};
}

pii update(int idx, int value, int node, int nodeLeft, int nodeRight) {
    if (nodeRight < idx || idx < nodeLeft)
        return tree[node];
    if (nodeLeft == nodeRight)
        return tree[node] = {value, value};

    int mid = (nodeLeft + nodeRight) / 2;
    pii leftResult = update(idx, value, node * 2, nodeLeft, mid);
    pii rightResult = update(idx, value, node * 2 + 1, mid + 1, nodeRight);
    return tree[node] = {min(leftResult.first, rightResult.first), max(leftResult.second, rightResult.second)};
}

int arr[MAX];

int main(void) {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    int N, M;
    cin >> N >> M;

    tree.assign(N * 4, {INF, -1});

    for (int i = 1; i <= N; i++) {
        cin >> arr[i];
        update(arr[i], i, 1, 1, N);
    }

    for (int i = 0; i < M; i++) {
        int op, a, b;
        cin >> op >> a >> b;

        if (op == 1) {
            update(arr[b], a, 1, 1, N);
            update(arr[a], b, 1, 1, N);
            swap(arr[a], arr[b]);
        } else {
            pii result = query(a, b, 1, 1, N);
            int diff = b - a;
            if (result.second - result.first == diff)
                cout << "YES\n";
            else
                cout << "NO\n";
        }
    }
    return 0;
}
