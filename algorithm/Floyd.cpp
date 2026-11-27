// Floyd-Warshall 全點對最短路 O(V^3)
// 初始化 d[i][i] = 0，沒有邊設 INF
// 跑完後若 d[i][i] < 0 代表有負環
const long long INF = 1e18;
long long d[505][505];
void floyd(int n) {
  for(int k=0; k<n; k++)
    for(int i=0; i<n; i++)
      for(int j=0; j<n; j++) {
        if(d[i][k] == INF) break;
        if(d[k][j] < INF)
          d[i][j] = min(d[i][j],
                        d[i][k] + d[k][j]);
      }
}
