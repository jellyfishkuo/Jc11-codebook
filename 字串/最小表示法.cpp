// 最小表示法：回傳字典序最小的循環同構起點
// 答案為 s.substr(k) + s.substr(0, k)，O(n)
int minRotation(const string& s) {
  int n = s.size(), i = 0, j = 1, k = 0;
  while(i < n && j < n && k < n) {
    char a = s[(i+k) % n], b = s[(j+k) % n];
    if(a == b) { k++; continue; }
    if(a > b) i += k + 1;
    else j += k + 1;
    if(i == j) j++;
    k = 0;
  }
  return min(i, j);
}
