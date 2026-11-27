// 最小費用最大流（SPFA 找最短增廣路）
// 例題：M 個月的生產/銷售/囤貨，求最大利潤
#define maxn 225
#define INF 0x3f3f3f3f
struct Edge {
  int u, v, cap, flow, cost;
};
// 點數, 邊數, 源點, 匯點
int n, m, s, t;
vector<vector<int>> G;
vector<Edge> edges;
bool inqueue[maxn];
long long dis[maxn];
int parent[maxn];
long long outFlow[maxn];
void addEdge(int u,int v,int cap,int cost) {
  edges.emplace_back(Edge{u,v,cap,0,cost});
  edges.emplace_back(Edge{v,u,0,0,-cost});
  m = edges.size();
  G[u].emplace_back(m - 2);
  G[v].emplace_back(m - 1);
}
// 用 SPFA 找費用最短的增廣路，沿路推流
bool SPFA(long long& maxFlow, long
    long& minCost) {
  // memset(outFlow, 0x3f, sizeof(outFlow));
  memset(dis, 0x3f, sizeof(dis));
  memset(inqueue, false, sizeof(inqueue));
  queue<int> q;
  q.push(s);
  dis[s] = 0;
  inqueue[s] = true;
  outFlow[s] = INF;
  while (!q.empty()) {
    int u = q.front();
    q.pop();
    inqueue[u] = false;
    for (const int edgeIndex: G[u]) {
      const Edge& edge = edges[edgeIndex];
      if ((edge.cap > edge.flow) &&
        (dis[edge.v] > dis[u] + edge.cost)) {
        dis[edge.v] = dis[u] + edge.cost;
        parent[edge.v] = edgeIndex;
        outFlow[edge.v] = min(outFlow[u],
          (long long)(edge.cap - edge.flow));
        if (!inqueue[edge.v]) {
          q.push(edge.v);
          inqueue[edge.v] = true;
        }
      }
    }
  }
  // 最短路費用 > 0 代表再流只會虧錢，停止
  if (dis[t] > 0) return false;
  maxFlow += outFlow[t];
  minCost += dis[t] * outFlow[t];
  // 沿 parent 回溯更新正向邊與反向邊的流量
  int curr = t;
  while (curr != s) {
    edges[parent[curr]].flow += outFlow[t];
    edges[parent[curr]^1].flow -= outFlow[t];
    curr = edges[parent[curr]].u;
  }
  return true;
}
long long MCMF() {
  long long maxFlow = 0, minCost = 0;
  while (SPFA(maxFlow, minCost));
  return minCost;
}
int main() {
  int T;
  scanf("%d", &T);
  for (int Case = 1; Case <= T; ++Case){
    // M: 月數, I: 每月囤貨成本
    int M, I;
    scanf("%d %d", &M, &I);
    // 點數
    n = M + M + 2;
    G.assign(n + 5, vector<int>());
    edges.clear();
    s = 0;
    t = M + M + 1;
    for (int i = 1; i <= M; ++i) {
      int produceCost, produceMax,
          sellPrice, sellMax, inventoryMonth;
      scanf("%d %d %d %d %d", &produceCost,
          &produceMax, &sellPrice, &sellMax,
          &inventoryMonth);
      addEdge(s, i, produceMax, produceCost);
      addEdge(M + i, t, sellMax, -sellPrice);
      for (int j=0; j<=inventoryMonth; ++j) {
        if (i + j <= M)
          addEdge(i, M + i + j, INF, I * j);
      }
    }
    printf("Case %d: %lld\n", Case, -MCMF());
  }
  return 0;
}