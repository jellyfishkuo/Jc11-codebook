// 倍增 LCA：預處理 O(n log n)，查詢 O(log n)
// 順便求樹上兩點距離
#define maxn 100005
struct Edge { int u, v, w; };
vector<vector<Edge>> G; // tree
// fa[u][i]: u 的第 2^i 個祖先
int fa[maxn][31];
long long dis[maxn][31];
int dep[maxn];// 深度
void dfs(int u, int p) {// 預處理 fa
  fa[u][0] = p; // 第 2^0 個祖先就是父節點
  dep[u] = dep[p] + 1;
  // 第 2^i 個祖先 = 第 2^(i-1) 個祖先的
  //   第 2^(i-1) 個祖先
  for (int i = 1; i < 31; ++i) {
    fa[u][i] = fa[fa[u][i - 1]][i - 1];
    dis[u][i] = dis[fa[u][i - 1]][i - 1] +
        dis[u][i - 1];
  }
  // 走訪子節點
  for (Edge& edge: G[u]) {
    if (edge.v == p) continue;
    dis[edge.v][0] = edge.w;
    dfs(edge.v, u);
  }
}
long long lca(int x, int y) {
  // 求 lca 並回傳 dis(x, lca) + dis(lca, y)
  // 讓 y 比 x 深
  if (dep[x] > dep[y]) swap(x, y);
  int deltaDep = dep[y] - dep[x];
  long long res = 0;
  // 讓 y 跳到和 x 同深度
  for (int i = 0; deltaDep != 0; ++i,
      deltaDep >>= 1)
    if (deltaDep & 1)
      res += dis[y][i], y = fa[y][i];
  if (y == x) // 其中一點是另一點的祖先
    return res;
  // 兩點一起往上跳，但不能跳到同一點
  for (int i = 30; i >= 0 && y != x; --i) {
    if (fa[x][i] != fa[y][i]) {
      res += dis[x][i] + dis[y][i];
      x = fa[x][i];
      y = fa[y][i];
    }
  }
  // 跳完後 x, y 的父節點就是 lca
  res += dis[x][0] + dis[y][0];
  return res;
}
int main() {
  int n, q;
  while (~scanf("%d", &n) && n) {
    int v, w;
    G.assign(n + 5, vector<Edge>());
    for (int i = 1; i <= n - 1; ++i) {
      scanf("%d %d", &v, &w);
      G[i + 1].push_back({i + 1, v + 1, w});
      G[v + 1].push_back({v + 1, i + 1, w});
    }
    dfs(1, 0);
    scanf("%d", &q);
    int u;
    while (q--) {
      scanf("%d %d", &u, &v);
      printf("%lld%c", lca(u + 1, v + 1), (q)
          ? ' ' : '\n');
    }
  }
}