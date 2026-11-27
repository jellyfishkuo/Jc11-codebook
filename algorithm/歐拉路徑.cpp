// 歐拉路徑 (Hierholzer) O(V + E)，有向圖
// 存在條件：至多一點 out - in = 1（起點），
//   至多一點 in - out = 1，其餘 in = out，且連通
// 無向圖：奇點數 0 或 2，每條邊要標記 used
// 回傳路徑上的點；長度 != E + 1 代表不存在
vector<int> euler(int n, int s,
                  vector<vector<int>>& G) {
  vector<int> ptr(n, 0), path, st = {s};
  while(!st.empty()) {
    int u = st.back();
    if(ptr[u] < (int)G[u].size())
      st.push_back(G[u][ptr[u]++]);
    else {
      path.push_back(u);
      st.pop_back();
    }
  }
  reverse(path.begin(), path.end());
  return path;
}
