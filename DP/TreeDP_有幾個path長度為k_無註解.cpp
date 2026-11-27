#define maxn 50005
#define maxk 505
// 樹上長度恰為 k 的路徑數
// dp[u][i]: u 子樹中與 u 距離為 i 的點數
long long dp[maxn][maxk];
vector<vector<int>> G;
int n, k;
long long res = 0;
void dfs(int u, int p) {
  // u 自己（距離 0）
  dp[u][0] = 1;
  for (int v: G[u]) {
    if (v == p) continue;
    dfs(v, u);
    for (int i = 1; i <= k; ++i) {
      // v 子樹距離 i-1 => 對 u 是距離 i
      dp[u][i] += dp[v][i - 1];
    }
  }
  // 以 u 為端點、往下長度 k 的路徑
  res += dp[u][k];
  long long cnt = 0;
  for (int v: G[u]) {
    // 經過 u、兩端在不同子樹的路徑
    if (v == p) continue;
    for (int x = 0; x <= k - 2; ++x) {
      cnt +=
        dp[v][x]*(dp[u][k-x-1]-dp[v][k-x-2]);
    }
  }
  res += cnt / 2;
}
int main() {
  ...
  dfs(1, -1);
}