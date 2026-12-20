#include <iostream>

using namespace std;
 
using llint = long long;
 
int M, arr[250004], factor[250004];
 
int calculateFactor(int x, int y) {
  llint currentX = x, currentY = y;
  for (int i = 0; i < 20; i++) currentX *= 2;
 
  for (int i = -20; i < 0; i++) {
    if (currentX <= currentY) return i;
    currentX /= 2;
  }
  for (int i = 0; i < 20; i++) {
    if (currentX <= currentY) return i;
    currentY *= 2;
  }
  return 20;
}
 
int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  cin >> M;
  for (int i = 0; i < M; i++) cin >> arr[i];
 
  for (int i = 1; i < M; i++) factor[i] = calculateFactor(arr[i - 1], arr[i]);
 
  llint result = 0;
 
  for (int i = 1; i < M; i++)
    if (factor[i] > 0) {
      result += factor[i];
      factor[i + 1] += factor[i];
    }
 
  cout << result << '\n';
}
