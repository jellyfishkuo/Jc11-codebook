// KM：二分圖最大權完美匹配（n x n 權重 W）
#define maxn 505
int W[maxn][maxn];
int Lx[maxn], Ly[maxn];
bool S[maxn], T[maxn];
// L[j] = i: T_j 配給 S_i，-1 表示未匹配
int L[maxn];
int n;
bool match(int i) {
  S[i] = true;
  for (int j = 0; j < n; ++j) {
    // 頂標條件 Lx[i] + Ly[j] >= W[i][j]，
    // 只走相等子圖（等號成立）的邊
    if (Lx[i] + Ly[j] == W[i][j] && !T[j]) {
      T[j] = true;
      if ((L[j] == -1) || match(L[j])) {
        L[j] = i;
        return true;
      }
    }
  }
  return false;
}
// 調整頂標：取最小的 diff 修改交錯樹上的點，
// 讓相等子圖多出新的邊，保證得到最大權匹配
void update() {
  int diff = 0x3f3f3f3f;
  for (int i = 0; i < n; ++i) {
    if (S[i]) {
      for (int j = 0; j < n; ++j) {
        if (!T[j]) diff = min(diff, Lx[i] +
            Ly[j] - W[i][j]);
      }
    }
  }
  for (int i = 0; i < n; ++i) {
    if (S[i]) Lx[i] -= diff;
    if (T[i]) Ly[i] += diff;
  }
}
void KM() {
  for (int i = 0; i < n; ++i) {
    L[i] = -1;
    Lx[i] = Ly[i] = 0;
    for (int j = 0; j < n; ++j)
      Lx[i] = max(Lx[i], W[i][j]);
  }
  for (int i = 0; i < n; ++i) {
    while(1) {
      memset(S, false, sizeof(S));
      memset(T, false, sizeof(T));
      if (match(i)) break;
      else update(); // 找不到增廣路就調整頂標
    }
  }
}
int main() {
  while (scanf("%d", &n) != EOF) {
    for (int i = 0; i < n; ++i)
      for (int j = 0; j < n; ++j)
        scanf("%d", &W[i][j]);
    KM();
    int res = 0;
    for (int i = 0; i < n; ++i) {
      if (i != 0) printf(" %d", Lx[i]);
      else printf("%d", Lx[i]);
      res += Lx[i];
    }
    puts("");
    for (int i = 0; i < n; ++i) {
      if (i != 0) printf(" %d", Ly[i]);
      else printf("%d", Ly[i]);
      res += Ly[i];
    }
    puts("");
    printf("%d\n", res);
  }
  return 0;
}