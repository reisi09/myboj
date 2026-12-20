#include <bits/stdc++.h>
using namespace std;
int main(void){
    int n;cin>>n;
    long long ans = 0;
    int len1 = 0,len2 = 0;
    bool change = true;
    for(int i = 0;i<n;i++){
        long long int a;cin>>a;
        if(a){
            change = false;
            ans += a;
            len2 =1;
            continue;
        }
        if(change){
            len1++;
        }
        else{
            len2++;
        }
        if(len2 == 2){
            len2 = 0;
            ans ++;
        }
    }
    long long total = len1+len2;
    ans += total/2;
    cout<<ans<<"\n";
    return 0;
}
