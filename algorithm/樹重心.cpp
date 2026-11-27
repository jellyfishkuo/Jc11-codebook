// 樹重心：刪掉後「最大子樹」最小的點，O(n)
// 點 1 ~ n，dfs(1, 0) 後 cent 為其中一個重心
const int maxn = 2e5 + 5;
int n, sz[maxn], cent, best = INT_MAX;
vector<int> G[maxn];
void dfs(int u, int p) {
  sz[u] = 1;
  int mx = 0; // u 最大的子樹大小
  for(int v : G[u]) if(v != p) {
    dfs(v, u);
    sz[u] += sz[v];
    mx = max(mx, sz[v]);
  }
  mx = max(mx, n - sz[u]); // 往父親方向的那塊
  if(mx < best) best = mx, cent = u;
}
