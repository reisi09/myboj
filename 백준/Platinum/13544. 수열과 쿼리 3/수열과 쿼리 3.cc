#include <bits/stdc++.h>
using namespace std;

const int MAX_N = 100001;

int n;
int arr[MAX_N];
vector<int> segmentTree[MAX_N * 4];

void buildTree(int node, int start, int end) {
    vector<int>& currentNode = segmentTree[node];

    if (start == end) {
        currentNode.push_back(arr[start]);
        return;
    }

    int mid = (start + end) / 2;
    buildTree(node * 2, start, mid);
    buildTree(node * 2 + 1, mid + 1, end);

    vector<int>& leftChild = segmentTree[node * 2];
    vector<int>& rightChild = segmentTree[node * 2 + 1];

    int leftIndex = 0, rightIndex = 0;
    while (leftIndex < leftChild.size() && rightIndex < rightChild.size()) {
        if (leftChild[leftIndex] <= rightChild[rightIndex])
            currentNode.push_back(leftChild[leftIndex++]);
        else
            currentNode.push_back(rightChild[rightIndex++]);
    }

    while (leftIndex < leftChild.size())
        currentNode.push_back(leftChild[leftIndex++]);

    while (rightIndex < rightChild.size())
        currentNode.push_back(rightChild[rightIndex++]);
}

int rangeQuery(int node, int start, int end, int left, int right, int value) {
    vector<int>& currentNode = segmentTree[node];

    if (right < start || end < left) return 0;
    if (left <= start && end <= right)
        return currentNode.end() - upper_bound(currentNode.begin(), currentNode.end(), value);

    int mid = (start + end) / 2;
    return rangeQuery(node * 2, start, mid, left, right, value)
        + rangeQuery(node * 2 + 1, mid + 1, end, left, right, value);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;
    for (int i = 1; i <= n; i++) cin >> arr[i];

    buildTree(1, 1, n);
    int last = 0;
    int queries; cin >> queries;
    while (queries--) {
        int left, right, value; cin >> left >> right >> value;
        left ^= last; right ^= last; value ^= last;
        int temp = rangeQuery(1, 1, n, left, right, value);
        cout << temp << '\n';
        last = temp;
    }
}
