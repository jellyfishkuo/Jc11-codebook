// 拓撲排序 (Kahn) O(V + E)，點 0 ~ n-1
// 回傳拓撲序；長度 < n 代表有環
vector<int> topo(int n,
                 vector<vector<int>>& G) {
  vector<int> in(n), res;
  for(int u=0; u<n; u++)
    for(int v : G[u]) in[v]++;
  queue<int> q; // 字典序最小改用 min-heap
  for(int u=0; u<n; u++)
    if(!in[u]) q.push(u);
  while(!q.empty()) {
    int u = q.front(); q.pop();
    res.push_back(u);
    for(int v : G[u])
      if(--in[v] == 0) q.push(v);
  }
  return res;
}
