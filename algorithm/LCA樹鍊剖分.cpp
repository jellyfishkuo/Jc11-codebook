#define maxn 5005
// 樹鍊剖分求 LCA
// 例題：求樹上兩點路徑的中點；
//   路徑長為奇數時沒有單一中點，輸出中間兩點
int dfn[maxn];
int parent[maxn];
int depth[maxn];
int subtreeSize[maxn];
int top[maxn];  // 所在重鍊的頂點
int dfnToNode[maxn];  // dfn 轉回節點編號
int hson[maxn];  // 重兒子
int dfsTime = 1;
vector<vector<int>> G;  //tree
// 第一次 DFS：parent、depth、subtreeSize、hson
void dfs1(int u, int p) {
  parent[u] = p;
  hson[u] = -1;
  subtreeSize[u] = 1;
  for (int v: G[u]) {
    if (v != p) {
      depth[v] = depth[u] + 1;
      dfs1(v, u);
      subtreeSize[u] += subtreeSize[v];
      if (hson[u] == -1 ||
        subtreeSize[hson[u]]<subtreeSize[v]){
        hson[u] = v;
      }
    }
  }
}
// 第二次 DFS：剖分，t 為目前重鍊的頂點（根的 t =
//   根）
void dfs2(int u, int t) {
  top[u] = t;
  dfn[u] = dfsTime;
  dfnToNode[dfsTime] = u;
  ++dfsTime;
  // 葉子沒有重兒子
  if (hson[u] == -1) return;
  // 先走重兒子，同一條重鍊的 dfn 才會連續
  dfs2(hson[u], t);
  for (int v: G[u]) {
    if (v != parent[u] && v != hson[u])
      dfs2(v, v);
  }
}
// 不斷讓鍊頂較深的點跳到鍊頂的父節點，
// 跳到同一條鍊時，深度小的就是 LCA
int LCA(int u, int v) {
  while (top[u] != top[v]) {
    if (depth[top[u]] > depth[top[v]])
      u = parent[top[u]];
    else
      v = parent[top[v]];
  }
  return (depth[u] > depth[v]) ? v : u;
}
int getK_parent(int u, int k) {
  while (k-- && (u != -1)) u = parent[u];
  return u;
}
int main() {
  int n;
  while (scanf("%d", &n) && n) {
    dfsTime = 1;
    G.assign(n + 5, vector<int>());
    int u, v;
    for (int i = 1; i < n; ++i) {
      scanf("%d %d", &u, &v);
      G[u].emplace_back(v);
      G[v].emplace_back(u);
    }
    dfs1(1, -1);
    dfs2(1, 1);
    int q;
    scanf("%d", &q);
    for (int i = 0; i < q; ++i) {
      scanf("%d %d", &u, &v);
      // 先求 LCA
      int lca = LCA(u, v);
      // 路徑長（邊數）
      int dis = depth[u] + depth[v] - 2
          * depth[lca];
      // 讓 v 不比 u 淺
      if (depth[u] > depth[v]) swap(u, v);
      if (u == v) {
        printf("The fleas meet at %d.\n", u);
      }
      else if (dis % 2 == 0) {
        // 路徑長為偶數 -> 有唯一中點
        printf("The fleas meet at %d.\n",
            getK_parent(v, dis / 2));
      }
      else {
        // 路徑長為奇數 -> 中間兩點
        if (depth[u] == depth[v]) {
          int x = getK_parent(u, dis / 2);
          int y = getK_parent(v, dis / 2);
          if (x > y) swap(x, y);
          printf("The fleas jump forever "
                 "between %d and %d.\n", x, y);
        }
        else {
          // 技巧：深的點 v 往上 dis/2 步得 y，
          // x 為 y 的父節點，x、y 即為中間兩點
          // （往下不好找，所以從深的點往上跳）
          int y = getK_parent(v, dis / 2);
          int x = getK_parent(y, 1);
          if (x > y) swap(x, y);
          printf("The fleas jump forever "
                 "between %d and %d.\n", x, y);
        }
      }
    }
  }
}