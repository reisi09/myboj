#include <iostream>
#include <string>
#define INT_MAX 100002

using namespace std;

int n, ans; // n :  장소의 수 N(3<=N<=100,000)
int honey[INT_MAX]; // honey[i] : i번째 장소에서 꿀을 딸 수 있는 양
int psum[INT_MAX]; //누적합 저장 배열
/*
두 마리가 모두 지나간 장소에서는 두 마리 모두 표시된 양 만큼의 꿀을 딴다. (벌통이 있는 장소에서도 같다.)
벌이 시작한 장소에서는 어떤 벌도 꿀을 딸 수 없다.
*/

int main() {
    //input
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    cin >> n;  
    for(int i=1; i<=n; i++) {
        cin >> honey[i];
        psum[i] = psum[i-1] + honey[i]; // 누적합 저장
    }
        

    //solve (누적합) 
    
    int Bx, By; // Bx : 첫번째 벌의 인덱스 , By: 두번째 벌의 인덱스
    int home; // home : 꿀통의 인덱스
    Bx = By = home = 0;

    int first_honey = 0, second_honey = 0;

    // i) 벌 벌 꿀통
    /*
    첫번째 벌의 위치 : 1
    꿀통의 위치 : n
    두번째 벌의 위치만 이동하며 탐색
    */
    Bx = 1;
    home = n;
    for(int i=Bx+1; i<home; i++) { // (첫번째 벌의 위치 < 두번째 벌의 위치(i) < 꿀통의 위치)
        first_honey = psum[home] - (honey[Bx] + honey[i]);
        second_honey = psum[home] - psum[i];
        ans = max(ans , first_honey + second_honey);
       // cout << first_honey << " " << second_honey << " " << ans << "\n";
    }

    // ii) 꿀통 벌 벌
    /*
    꿀통의 위치 : 1
    두번째 벌의 위치 : n
    첫번째 벌의 위치만 이동하며 탐색
    */
    By = n;
    home = 1;
    for(int i=home+1; i<By; i++) { // (꿀통의 위치 < 첫번째 벌의 위치(i) < 두번째 벌의 위치)
        first_honey = psum[i] - honey[i];
        second_honey = psum[By] - (honey[By] + honey[i]);
        ans = max(ans , first_honey + second_honey);
        //cout << first_honey << " " << second_honey << " " << ans << "\n";
    }


    // iii) 벌 꿀통 벌
    /*
    첫번째 벌의 위치 : 1
    두번째 벌의 위치 : n
    꿀통의 위치만 이동하며 탐색
    */
    Bx = 1;
    By = n;
    for(int i = Bx+1; i<By; i++) { // (첫번째 벌의 위치 < 꿀통의 위치(i) < 두번째 벌의 위치)
        first_honey = psum[i] - honey[Bx];
        second_honey = psum[By] - (psum[i - 1] + honey[By]);
        ans = max(ans , first_honey + second_honey);
        //cout << first_honey << " " << second_honey << " " << ans << "\n";
    }

    cout << ans;
}