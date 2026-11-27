// 數位 DP：計算 [L, R] 中滿足條件的數字個數
//   答案 = solve(R) - solve(L - 1)
// 範例：不包含數字 4 的個數
int digits[20];
// dp[pos][0]: 不受上限且非前導零時的記憶化
long long dp[20][2];

long long dfs(int pos, bool limit,
    bool lead) {
  if (pos < 0) return 1; // 成功構造出一個數字
  if (!limit && !lead && dp[pos][0] != -1)
    return dp[pos][0];

  int up = limit ? digits[pos] : 9;
  long long ans = 0;

  for (int i = 0; i <= up; ++i) {
    if (i == 4) continue; // 跳過不合法的數位
    ans += dfs(pos - 1, limit &&
        (i == digits[pos]), lead
            && (i == 0));
  }

  if (!limit && !lead)
    dp[pos][0] = ans;
  return ans;
}

long long solve(long long n) {
  int len = 0;
  while (n) {
    digits[len++] = n % 10;
    n /= 10; }
  memset(dp, -1, sizeof(dp));
  return dfs(len - 1, true, true);
}