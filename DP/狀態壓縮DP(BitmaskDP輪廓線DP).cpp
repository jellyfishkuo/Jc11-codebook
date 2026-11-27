// 狀態壓縮 DP：用二進位表示集合
//   （TSP、棋盤放置等）
// 範例 TSP：經過每個點恰一次的最短路徑
int dist_mat[20][20];
// dp[mask][u]: 走過 mask、停在 u
int dp[1 << 20][20];

int solve_tsp(int n) {
  memset(dp, 0x3f, sizeof(dp));
  for (int i = 0; i < n; ++i)
    dp[1 << i][i] = 0; // 起點初始化

  for (int mask = 1; mask <
      (1 << n); ++mask) {
    for (int u = 0; u < n; ++u) {
      if (!(mask & (1 << u)))
        continue;
        // u 必須在目前的集合中
      for (int v = 0; v < n; ++v) {
        if (mask & (1 << v))
          continue;
          // v 必須不在目前的集合中
        int next_mask = mask | (1 << v);
        dp[next_mask][v] =
          min(dp[next_mask][v], dp[mask][u] +
              dist_mat[u][v]);
      }
    }
  }
  return dp[(1 << n) - 1][0];
  // 假設最終回到節點 0
}