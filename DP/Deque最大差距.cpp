// 兩人輪流從 deque 兩端取數，求先手最大分差
// dp[l][r] = 剩 [l, r] 時，先手能領先的最大分數
// dp[l][r] = max(a[l] - dp[l+1][r], a[r] -
//   dp[l][r-1])
// （換手後對方領先多少就要扣回來）
#define maxn 3005
bool vis[maxn][maxn];
long long dp[maxn][maxn];
long long a[maxn];
long long solve(int l, int r) {
  if (l > r) return 0;
  if (vis[l][r]) return dp[l][r];
  vis[l][r] = true;
  long long res = a[l] - solve(l + 1, r);
  res = max(res, a[r] - solve(l, r - 1));
  return dp[l][r] = res;
}
int main() {
  ...
  printf("%lld\n", solve(1, n));
}