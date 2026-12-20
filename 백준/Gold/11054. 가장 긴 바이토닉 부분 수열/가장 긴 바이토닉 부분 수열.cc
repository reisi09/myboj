#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

vector<int> LIS(const vector<int>& arr) {
    vector<int> lis(arr.size(), 1);
    vector<int> tail;
    
    for (int i = 0; i < arr.size(); ++i) {
        auto it = lower_bound(tail.begin(), tail.end(), arr[i]);
        if (it == tail.end()) {
            tail.push_back(arr[i]);
        } else {
            *it = arr[i];
        }
        lis[i] = tail.size();
    }
    
    return lis;
}

vector<int> LDS(const vector<int>& arr) {
    vector<int> lds(arr.size(), 1);
    vector<int> tail;
    
    for (int i = arr.size() - 1; i >= 0; --i) {
        auto it = lower_bound(tail.begin(), tail.end(), arr[i]);
        if (it == tail.end()) {
            tail.push_back(arr[i]);
        } else {
            *it = arr[i];
        }
        lds[i] = tail.size();
    }
    
    return lds;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int n;
    cin >> n;
    
    vector<int> ori(n);
    for (int i = 0; i < n; ++i) {
        cin >> ori[i];
    }
    
    vector<int> lis = LIS(ori);
    vector<int> lds = LDS(ori);
    
    int ans = 0;
    for (int i = 0; i < n; ++i) {
        ans = max(ans, lis[i] + lds[i] - 1);
    }
    
    cout << ans << endl;
    
    return 0;
}
