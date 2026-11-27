// 珂朵莉樹 (ODT)：用 set 存值相同的區間
// 有區間賦值且資料隨機時才保證複雜度
struct Node {
  long long l, r;
  mutable long long val;
  Node(long long l, long long r,
      long long val)
    : l(l), r(r), val(val){}
  bool operator<(const Node& other) const {
    return this->l < other.l;
  }
};
set<Node> chthollyTree;
// 把 [l, r] 切成 [l, pos-1] 和 [pos, r]
set<Node>::iterator split(long long pos) {
  // 找第一個左端點 >= pos 的區間
  set<Node>::iterator it =
      chthollyTree.lower_bound(Node(pos, 0,
      0));
  // 左端點剛好是 pos
  if (it != chthollyTree.end() &&
      it->l == pos)
    return it;
  // 否則前一個區間一定包含 pos（區間不重疊）
  --it;
  long long l = it->l, r = it->r;
  long long val = it->val;
  chthollyTree.erase(it);
  chthollyTree.insert(Node(l, pos-1, val));
  // 回傳左端點為 pos 的區間
  return
      chthollyTree.insert(Node(pos, r,
      val)).first;
}
// 區間賦值
void assign(long long l, long long r,
    long long val) {
  // 注意：一定要先 split(r+1) 再 split(l)，
  //   反過來的話 begin 可能會被 split 弄失效
  set<Node>::iterator end = split(r + 1),
      begin = split(l);
  // 刪掉 [l, r] 內所有區間
  chthollyTree.erase(begin, end);
  // 插回一整段 [l, r]
  chthollyTree.insert(Node(l, r, val));
}
// 區間加值（逐個區間加）
void add(long long l, long long r,
    long long val) {
  set<Node>::iterator end = split(r + 1);
  set<Node>::iterator begin = split(l);
  for (set<Node>::iterator it = begin; it
      != end; ++it)
    it->val += val;
}
// 區間第 k 小：把每段丟進 vector 排序
long long getKthSmallest(long long l, long
    long r, long long k) {
  set<Node>::iterator end = split(r + 1);
  set<Node>::iterator begin = split(l);
  // pair: (值, 區間長度)
  vector<pair<long long, long long>> vec;
  for (set<Node>::iterator it = begin; it !=
      end; ++it) {
    vec.push_back({it->val, it->r -
        it->l + 1});
  }
  sort(vec.begin(), vec.end());
  for (const pair<long long, long
      long>& p: vec) {
    k -= p.second;
    if (k <= 0) return p.first;
  }
  // 正常不會執行到這裡
  return -1;
}
// 快速冪
long long qpow(long long x, long long n,
    long long mod) {
  long long res = 1;
  x %= mod;
  while (n) {
    if (n & 1) res = res * x % mod;
    n >>= 1;
    x = x * x % mod;
  }
  return res;
}
// 區間 n 次方和 mod
long long sumOfPow(long long l, long long r,
    long long n, long long mod) {
  long long total = 0;
  set<Node>::iterator end = split(r + 1);
  set<Node>::iterator begin = split(l);
  for (set<Node>::iterator it = begin; it !=
      end; ++it) {
    total = (total+qpow(it->val,n,mod) *
        (it->r-it->l+1))%mod;
  }
  return total;
}