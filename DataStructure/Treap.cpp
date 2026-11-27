// Treap（split / merge 版），期望 O(log n)
// insert(v) 插入, erase(v) 刪除一個 v
// rnk(v) 比 v 小的個數, kth(k) 第 k
//   小(1-based)
const int maxn = 2e5 + 5;
mt19937 rng(7122);
struct Node { int l, r, val, pri, sz; };
Node t[maxn];
int cnt, root;
int newNode(int v) {
  t[++cnt] = {0, 0, v, (int)rng(), 1};
  return cnt;
}
void pull(int x) {
  t[x].sz = 1 + t[t[x].l].sz + t[t[x].r].sz;
}
// 依值切開：a 中的值 <= k，b 中的值 > k
void split(int x, int k, int& a, int& b) {
  if(!x) { a = b = 0; return; }
  if(t[x].val <= k)
    a = x, split(t[x].r, k, t[x].r, b);
  else
    b = x, split(t[x].l, k, a, t[x].l);
  pull(x);
}
int merge(int a, int b) { // a 全部 <= b
  if(!a || !b) return a | b;
  if(t[a].pri > t[b].pri) {
    t[a].r = merge(t[a].r, b);
    pull(a); return a;
  }
  t[b].l = merge(a, t[b].l);
  pull(b); return b;
}
void insert(int v) {
  int a, b; split(root, v, a, b);
  root = merge(merge(a, newNode(v)), b);
}
void erase(int v) {
  int a, b, c;
  split(root, v, a, c);
  split(a, v - 1, a, b);
  // b 全是 v，去掉根
  b = merge(t[b].l, t[b].r);
  root = merge(merge(a, b), c);
}
int rnk(int v) {
  int a, b; split(root, v - 1, a, b);
  int r = t[a].sz;
  root = merge(a, b);
  return r;
}
int kth(int k) {
  int x = root;
  while(true) {
    int ls = t[t[x].l].sz;
    if(k <= ls) x = t[x].l;
    else if(k == ls + 1) return t[x].val;
    else k -= ls + 1, x = t[x].r;
  }
}
