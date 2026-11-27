// 數論分塊：floor(n/i) 只有 O(sqrt n) 種值
// 在 [l, r] 這段中 floor(n/i) 都等於 n/l
// 例：sum_{i=1..n} floor(n/i)，O(sqrt n)
long long divBlock(long long n) {
  long long res = 0;
  for(long long l=1, r; l<=n; l=r+1) {
    r = n / (n / l);
    res += (r - l + 1) * (n / l);
  }
  return res;
}
