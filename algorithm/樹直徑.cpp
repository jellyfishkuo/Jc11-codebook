// 樹直徑（兩次 DFS，邊權非負）O(n)，點 0 ~ n-1
// 從任一點找最遠點 a，再從 a 找最遠點 b
// dist(a, b) 即為直徑
vector<pair<int, long long>> T[200005];
long long dis[200005];
int farthest(int s, int n) {
  fill(dis, dis + n, -1);
  vector<int> st = {s};
  dis[s] = 0;
  int best = s;
  while(!st.empty()) {
    int u = st.back(); st.pop_back();
    if(dis[u] > dis[best]) best = u;
    for(auto [v, w] : T[u])
      if(dis[v] < 0) {
        dis[v] = dis[u] + w;
        st.push_back(v);
      }
  }
  return best;
}
long long diameter(int n) {
  int a = farthest(0, n);
  int b = farthest(a, n);
  return dis[b];
}
