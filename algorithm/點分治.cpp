// 點分治（重心分解）O(N log N)
// 統計經過重心的路徑，再遞迴各子樹
vector<pair<int,int>> g[N]; // (to, w)
bool vis[N]; int sz[N];
int calc_sz(int u, int p) {
  sz[u] = 1;
  for(auto [v, w] : g[u])
    if(v != p && !vis[v]) sz[u] += calc_sz(v, u);
  return sz[u];
}
int centroid(int u, int p, int tot) {
  for(auto [v, w] : g[u])
    if(v != p && !vis[v] && sz[v]*2 > tot)
      return centroid(v, u, tot);
  return u;
}
void collect(int u, int p, int d, vector<int>& ds) {
  ds.push_back(d); // 收集 u 到重心的距離
  for(auto [v, w] : g[u])
    if(v != p && !vis[v]) collect(v, u, d+w, ds);
}
void solve(int u) {
  int c = centroid(u, 0, calc_sz(u, 0));
  vis[c] = 1;
  // 1. 先對 c 自己（距離 0）與各子樹 collect
  // 2. 合併答案；同子樹內的要扣掉（容斥）
  //    或：每處理完一棵子樹才把它加入計數表
  for(auto [v, w] : g[c]) if(!vis[v]) {
    vector<int> ds; collect(v, c, w, ds);
    // 用 ds 查詢計數表，再把 ds 加入計數表
  }
  // 清空計數表
  for(auto [v, w] : g[c]) if(!vis[v]) solve(v);
}
