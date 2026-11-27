vector<vector<int>> G;
int N, timer;
bool visited[105];
int dfn[105]; // DFS 序（第一次拜訪時間）
int low[105]; 
// 不經過父邊能回到的最小 dfn
int res;
// 割點數量
void tarjan(int u, int parent) {
  int child = 0;
  bool isCut = false;
  visited[u] = true;
  dfn[u] = low[u] = ++timer;
  for (int v: G[u]) {
    if (!visited[v]) {
      ++child;
      tarjan(v, u);
      low[u] = min(low[u], low[v]);
      if (parent != -1 && low[v] >= dfn[u])
        isCut = true;
    }
    else if (v != parent)
      low[u] = min(low[u], dfn[v]);
  }
// 根節點：有兩個以上子樹才是割點
  if (parent == -1 && child >= 2)
    isCut = true;
  if (isCut) ++res;
}