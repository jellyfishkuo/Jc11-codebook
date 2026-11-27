/* 莫隊 O(N sqrt N)
  例題：詢問 [l, r] 內有幾對 x<=y 使區間 XOR 為 k
  用前綴 XOR：[x, y] 的 XOR =
    prefix[y] ^ prefix[x-1]
  維護 cnt[v] = 目前區間內 prefix 值為 v 的個數，
  區間左右端點各移動一格都是 O(1) 轉移
*/
#define maxn 100005
// prefix[i] = [1, i] 的 XOR
int prefix[maxn];
// 值域 < 2^20 (log2(1e6) ≈ 19.9)
long long cnt[1 << 20];
int sqrtQ;             // 塊大小 sqrt(n)
struct Query {
  int l, r, id;
  bool operator < (const Query&
      other) const {
    if (this->l / sqrtQ != other.l / sqrtQ)
      return this->l < other.l;
    // 奇偶塊交替排序（優化常數）
    if (this->l / sqrtQ & 1)
      return this->r < other.r;
    return this->r > other.r;
  }
};
Query querys[maxn];
long long ans[maxn];
long long res = 0;
int k;
void add(int x) {
  res += cnt[k ^ prefix[x]];
  ++cnt[prefix[x]];
}
void sub(int x) {
  --cnt[prefix[x]];
  res -= cnt[k ^ prefix[x]];
}
int main() {
  int n, m;
  scanf("%d %d %d", &n, &m, &k);
  sqrtQ = sqrt(n);
  for (int i = 1; i <= n; ++i) {
    scanf("%d", &prefix[i]);
    prefix[i] ^= prefix[i - 1];
  }
  for (int i = 1; i <= m; ++i) {
    scanf("%d %d", &querys[i].l,
        &querys[i].r);
    // 前綴 XOR：問 [l, r] 等於在 prefix 上問
    //   [l-1, r]
    --querys[i].l;
    querys[i].id = i;
  }
  sort(querys + 1, querys + m + 1);
  int l = 1, r = 0;
  for (int i = 1; i <= m; ++i) {
    while (l < querys[i].l) {
      sub(l);
      ++l;
    }
    while (l > querys[i].l) {
      --l;
      add(l);
    }
    while (r < querys[i].r) {
      ++r;
      add(r);
    }
    while (r > querys[i].r) {
      sub(r);
      --r;
    }
    ans[querys[i].id] = res;
  }
  for (int i = 1; i <= m; ++i){
    printf("%lld\n", ans[i]);
  }
  return 0;
}