// 區間 DP：切木棍，每次切的成本 = 當前木棍長度
int dp[55][55]; // dp[i][j]: 切完 cuts[i]~cuts[j] 的最小成本
int cuts[55];
int solve(int i, int j) {
  if (dp[i][j] != -1)
    return dp[i][j];
  // 中間沒有切點，不用再切
  if (i == j - 1)
    return dp[i][j] = 0;
  int cost = 0x3f3f3f3f;
  for (int m = i + 1; m < j; ++m) {
    // 枚舉第一刀的位置
    cost = min(cost, solve(i, m) + 
     solve(m, j) + cuts[j] - cuts[i]);
  }
  return dp[i][j] = cost;
}
int main() {   
  int l,n;
  while (scanf("%d", &l) != EOF && l){
    scanf("%d", &n);
    for (int i = 1; i <= n; ++i)
      scanf("%d", &cuts[i]);
    cuts[0] = 0;
    cuts[n + 1] = l;
    memset(dp, -1, sizeof(dp));
    printf("ans = %d.\n", solve(0,n+1));
  }
  return 0;
}