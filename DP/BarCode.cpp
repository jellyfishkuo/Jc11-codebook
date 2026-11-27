int N, K, M;
long long dp[55][55];
// dfs(n, k): 剩 n 個 unit 要分給 k 個 bar
// M: 一個 bar 最多幾個 unit
long long dfs(int n, int k) {
  if (k == 1) {
    return (n <= M);
  }
  if (dp[n][k] != -1)
    return dp[n][k];
  long long result = 0;
  // 留給後面的 bar 至少 1 個
  for (int i = 1; i < min(M + 1, n); ++i) {
    result += dfs(n - i, k - 1);
  }
  return dp[n][k] = result;
}
int main() {
  while
      (scanf("%d %d %d", &N, &K,
          &M) != EOF) {
    memset(dp, -1, sizeof(dp));
    printf("%lld\n", dfs(N, K));
  }
}