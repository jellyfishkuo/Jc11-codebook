// 約瑟夫問題：n 人圍圈，每數到第 k 個就淘汰，
// 回傳最後存活者編號（0-based）
// 例題：規定先砍 1 號，所以視為 n-1 人；
//   目標 13 號 -> 去掉 1 號變 12 -> 0-based 變
//     11

// O(n)
int getWinner(int n, int k) {
  int winner = 0;
  for (int i = 1; i <= n; ++i)
    winner = (winner + k) % i;
  return winner;
}

int main() {
  int n;
  while (scanf("%d", &n) != EOF && n){
    --n;
    for (int k = 1; k <= n; ++k){
      if (getWinner(n, k) == 11){
        printf("%d\n", k);
        break;
      }
    }
  }
  return 0;
}

// O(k log n)，k 小 n 大時使用
int josephus(int n, int k) {
  if (n == 1) return 0;
  if (k == 1) return n - 1;
  if (k > n) return (josephus(n-1,k)+k)%n;
  int res = josephus(n - n / k, k);
  res -= n % k;
  if (res < 0) res += n;      // mod n
  else res += res / (k - 1);  // 還原位置
  return res;
}
