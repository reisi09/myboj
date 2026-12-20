#include <bits/stdc++.h>
using namespace std;

vector<int> find_sequence(int n) {
    queue<pair<int, vector<int>>> q;
    set<int> visited;
    vector<int> start = {n};
    q.push({n, start});
    visited.insert(n);
    
    while (!q.empty()) {
        int cur = q.front().first;
        vector<int> seq = q.front().second;
        q.pop();
        
        if (cur == 1) {
            return seq;
        }
        
        if (cur % 3 == 0 && visited.find(cur / 3) == visited.end()) {
            vector<int> new_seq = seq;
            new_seq.push_back(cur / 3);
            q.push({cur / 3, new_seq});
            visited.insert(cur / 3);
        }
        
        if (cur % 2 == 0 && visited.find(cur / 2) == visited.end()) {
            vector<int> new_seq = seq;
            new_seq.push_back(cur / 2);
            q.push({cur / 2, new_seq});
            visited.insert(cur / 2);
        }
        
        if (cur - 1 >= 1 && visited.find(cur - 1) == visited.end()) {
            vector<int> new_seq = seq;
            new_seq.push_back(cur - 1);
            q.push({cur - 1, new_seq});
            visited.insert(cur - 1);
        }
    }
    
    return {};
}

int main(void) {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n;
    cin >> n;
    vector<int> sequence = find_sequence(n);
    cout << sequence.size() - 1 << endl;  // Print the number of operations
    for (int num : sequence) {
        cout << num << " ";
    }
    cout << endl;
    
    return 0;
}
