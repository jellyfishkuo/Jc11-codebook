// 例題：每個 SCC 選一個成本最小的點，
//   求總成本與方法數（同為最小的要數有幾個）
// 這裡有縮點但沒存，要存就開 ID[u] = SCC 編號
#define maxn 100005
#define MOD 1000000007
long long cost[maxn];
vector<vector<int>> G;
int SCC = 0;
stack<int> sk;
int dfn[maxn];
int low[maxn];
bool inStack[maxn];
int dfsTime = 1;
long long totalCost = 0;
long long ways = 1;
void dfs(int u) {
  dfn[u] = low[u] = dfsTime;
  ++dfsTime;
  sk.push(u);
  inStack[u] = true;
  for (int v: G[u]) {
    if (dfn[v] == 0) {
      dfs(v);
      low[u] = min(low[u], low[v]);
    }
    else if (inStack[v]) {
      // 在 stack 中 => 同一個 SCC 的 back edge
      low[u] = min(low[u], dfn[v]);
    }
  }
  // u 是 SCC 的根
  if (dfn[u] == low[u]) {
    long long minCost = 0x3f3f3f3f;
    int currWays = 0;
    ++SCC;
    while (1) {
      int v = sk.top();
      inStack[v] = 0;
      sk.pop();
      if (minCost > cost[v]) {
        minCost = cost[v];
        currWays = 1;
      }
      else if (minCost == cost[v]) {
        ++currWays;
      }
      if (v == u) break;
    }
    totalCost += minCost;
    ways = (ways * currWays) % MOD;
  }
}