// ST 表：O(n log n) 建表，O(1) 區間最小值
// （max / gcd 等可重複貢獻的運算都能用）
const int maxn = 2e5 + 5, LG = 18;
int st[LG][maxn], lg[maxn];
void build(int* a, int n) { // a[0..n-1]
  lg[1] = 0;
  for(int i=2; i<=n; i++) lg[i] = lg[i/2]+1;
  for(int i=0; i<n; i++) st[0][i] = a[i];
  for(int j=1; (1 << j) <= n; j++)
    for(int i=0; i + (1 << j) <= n; i++)
      st[j][i] = min(st[j-1][i],
          st[j-1][i + (1<<(j-1))]);
}
int query(int l, int r) { // [l, r]
  int k = lg[r - l + 1];
  return min(st[k][l], st[k][r-(1<<k)+1]);
}
