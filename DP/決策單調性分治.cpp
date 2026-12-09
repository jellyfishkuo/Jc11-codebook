// 決策單調性（分治優化）
// dp[i][j] = min_{k<j}(dp[i-1][k] + w(k, j))
// 要求最佳決策點 opt(j) 隨 j 遞增
// （w 滿足四邊形不等式即成立），O(K N log N)
using ll = long long;
const ll INF = 1e18;
ll pre[N], cur[N]; // pre = dp[i-1], cur = dp[i]
ll w(int k, int j); // 轉移代價，自行實作
void solve(int l, int r, int optl, int optr) {
  if(l > r) return;
  int m = (l + r) / 2, opt = optl;
  ll best = INF;
  for(int k = optl; k <= min(m-1, optr); k++) {
    ll v = pre[k] + w(k, m);
    if(v < best) best = v, opt = k;
  }
  cur[m] = best;
  solve(l, m-1, optl, opt);
  solve(m+1, r, opt, optr);
}
// 每層呼叫 solve(1, n, 0, n-1)，再 swap(pre, cur)
// 區間 dp (Knuth)：opt[i][j-1] <= opt[i][j]
//   <= opt[i+1][j]，枚舉範圍縮成 O(n^2)
