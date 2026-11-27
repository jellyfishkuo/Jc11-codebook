// DSU：路徑壓縮 + 按大小合併，近似 O(1)
struct DSU {
  vector<int> p, sz;
  DSU(int n) : p(n), sz(n, 1) {
    iota(p.begin(), p.end(), 0);
  }
  int find(int x) {
    return p[x] == x ? x : p[x] = find(p[x]);
  }
  bool unite(int a, int b) {
    a = find(a), b = find(b);
    if(a == b) return false;
    if(sz[a] < sz[b]) swap(a, b);
    p[b] = a; sz[a] += sz[b];
    return true;
  }
};
// Kruskal 最小生成樹 O(E log E)，點 0 ~ n-1
// 回傳總權重，不連通回傳 -1
struct E { int u, v; long long w; };
long long kruskal(int n, vector<E> es) {
  sort(es.begin(), es.end(),
    [](const E& a, const E& b) {
      return a.w < b.w;
    });
  DSU d(n);
  long long res = 0; int cnt = 0;
  for(auto& e : es)
    if(d.unite(e.u, e.v)) res += e.w, cnt++;
  return cnt == n - 1 ? res : -1;
}
