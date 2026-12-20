#include <iostream>
#include <map>
#include <string>
#include <queue>
#include <cstring>
#include <utility>
using namespace std;

int vis[10101] = {};
map<int, int> m;

int count(int start, int end, int val) {
    queue<pair<int, int>> q;

    q.push({start, val});
    vis[start] = true;

    while (!q.empty()) {
        int now = q.front().first;
        int cnt = q.front().second;
        q.pop();

        if (now == end) {
            return cnt;
        }

        for (int i = 0; i < 4; i++) {
            for (int j = 0; j <= 9; j++) {
                if (i == 0 && j == 0) {
                    continue;
                }

                string temp = to_string(now);

                if (i == 0) {
                    temp[0] = j + '0';
                }
                else if (i == 1) {
                    temp[1] = j + '0';
                }
                else if (i == 2) {
                    temp[2] = j + '0';
                }
                else if (i == 3) {
                    temp[3] = j + '0';
                }

                int next = stoi(temp);

                if (m.find(next) != m.end() && vis[next] == false) {
                    vis[next] = true;
                    q.push({next, cnt + 1});
                }
            }
        }
    }


    return -1;
}

int main(void) {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

   
    for (int i = 1000; i <= 9999; i++) {
        bool isPrime = true;

        for (int j = 2; j * j <= i; j++) {
            if (i % j == 0) {
                isPrime = false;
                break;
            }
        }

        if (isPrime) {
            m.insert({i, 0});
        }
    }

    int t;
    cin >> t;

    while (t--) {
        int a, b;
        cin >> a >> b;

        memset(vis, false, sizeof(vis));

        int ans = count(a, b, 0);

        if (ans == -1) {
            cout << "Impossible\n";
        }
        else {
            cout << ans << "\n";
        }
    }

    return 0;
}
