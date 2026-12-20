#include <bits/stdc++.h>
using namespace std;

int main(void){
    string origin, explode_code;
    cin >> origin >> explode_code;
    stack<char> st;
    
    int len = explode_code.size();
    
    for (char ch : origin) {
        st.push(ch);

        if (st.size() >= len) {
            string temp = "";
            for (int i = 0; i < len; ++i) {
                temp = st.top() + temp;
                st.pop();
            }
            
            if (temp != explode_code) {
                for (char cha : temp) {
                    st.push(cha);
                }
            }
        }
    }

    if (st.empty()) {
        cout << "FRULA\n";
    } 
    else {
        string ans = "";
        while (!st.empty()) {
            ans += st.top();
            st.pop();
        }
        reverse(ans.begin(), ans.end());
        cout << ans << "\n";
    }

    return 0;
}
