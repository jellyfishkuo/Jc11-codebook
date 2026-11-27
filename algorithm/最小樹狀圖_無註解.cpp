// 最小樹狀圖（朱劉演算法）O(VE)
// 回傳以 root 為根的最小有向生成樹權重，
// 不存在回傳
//   -1
const int maxn = 60 + 10;
const int inf = 0x3f3f3f3f;
struct Edge {
  int s, t, cap, cost;
}; // cap: 頻寬（可選）
int n, m, c;
int inEdge[maxn], idx[maxn],
    pre[maxn], vis[maxn];
// 1. 每個點選入邊中最小的一條
// 2. 找環，沒有環就結束
// 3. 把環縮成一點，更新其他點到環的邊權
int dirMST(vector<Edge> edges, int low) {
  int result = 0, root = 0, N = n;
  while(true) {
    memset(inEdge, 0x3f, sizeof(inEdge));
    // 每個點的最小入邊存在 inEdge
    // 可選：low 為 cap 下限
    for(const Edge& e : edges) {
      if(e.cap < low) continue;
      if(e.s!=e.t && e.cost<inEdge[e.t]) {
        inEdge[e.t] = e.cost;
        pre[e.t] = e.s;
      }
    }
    for(int i=0; i<N; i++) {
      if(i!=root && inEdge[i]==inf)
        return -1; // 有非根的點沒有入邊
    }
    int seq = inEdge[root] = 0;
    memset(idx, -1, sizeof(idx));
    memset(vis, -1, sizeof(vis));
    // 找出所有環並編號 seq
    for(int i=0; i<N; i++) {
      result += inEdge[i];
      int cur = i;
      while(vis[cur]!=i && idx[cur]==-1) {
        if(cur == root) break;
        vis[cur] = i;
        cur = pre[cur];
      }
      if(cur!=root && idx[cur]==-1) {
        for(int j=pre[cur]; j!=cur; j=pre[j])
          idx[j] = seq;
        idx[cur] = seq++;
      }
    }
    if(seq == 0) return result; // 沒有 cycle
    for(int i=0; i<N; i++)
      // 沒在環上的點各自編號
      if(idx[i] == -1) idx[i] = seq++;
    // 縮點並重新編號
    for(Edge& e : edges) {
      if(idx[e.s] != idx[e.t])
        e.cost -= inEdge[e.t];
      e.s = idx[e.s];
      e.t = idx[e.t];
    }
    N = seq;
    root = idx[root];
  }
}