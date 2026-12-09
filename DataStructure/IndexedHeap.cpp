// Indexed min-heap：以編號 id 管理鍵值，O(log n)
// 支援修改/刪除任意 id（dijkstra 的 decrease-key）
using ll = long long;
struct IdxHeap {
  vector<int> h, pos; // h: 堆；pos[id]: 位置，-1 不在堆
  vector<ll> key;
  IdxHeap(int n) : pos(n, -1), key(n) {}
  bool empty() { return h.empty(); }
  bool has(int id) { return pos[id] != -1; }
  void put(int i, int id) { h[i] = id; pos[id] = i; }
  void up(int i) {
    int id = h[i];
    for(; i && key[id] < key[h[(i-1)/2]]; i = (i-1)/2)
      put(i, h[(i-1)/2]);
    put(i, id);
  }
  void down(int i) {
    int id = h[i], n = h.size();
    for(int c; (c = 2*i+1) < n; i = c) {
      if(c+1 < n && key[h[c+1]] < key[h[c]]) c++;
      if(key[h[c]] >= key[id]) break;
      put(i, h[c]);
    }
    put(i, id);
  }
  void set(int id, ll k) { // 不存在就插入，存在就改值
    key[id] = k;
    if(!has(id)) { h.push_back(id); pos[id] = h.size()-1; }
    up(pos[id]); down(pos[id]);
  }
  int top() { return h[0]; } // 鍵值最小的 id
  void erase(int id) {
    int i = pos[id]; pos[id] = -1;
    int last = h.back(); h.pop_back();
    if(i == (int)h.size()) return;
    put(i, last); up(i); down(pos[last]);
  }
  int pop() { int t = h[0]; erase(t); return t; }
};
// dijkstra：h.set(v, d) 取代重複 push，堆大小 <= n
