// 李超線段樹：插入直線 y = kx + b，
// 查詢整數 x 處的最大值，O(log C)
// x 範圍 [0, MX)，求最小值就把 k, b 取負
using ll = long long;
const int MX = 1e6 + 5;
const ll NEG = LLONG_MIN;
struct Line { ll k, b; };
ll f(Line l, ll x) { return l.k * x + l.b; }
Line tr[MX * 4];
bool has[MX * 4];
void insert(Line nw, int i=1, int l=0,
            int r=MX-1) {
  if(!has[i]) {
    tr[i] = nw; has[i] = 1; return;
  }
  int m = (l + r) / 2;
  bool lef = f(nw, l) > f(tr[i], l);
  bool mid = f(nw, m) > f(tr[i], m);
  if(mid) swap(tr[i], nw); // 中點較大的留在節點
  if(l == r) return;
  if(lef != mid) insert(nw, i*2, l, m);
  else insert(nw, i*2+1, m+1, r);
}
ll query(int x, int i=1, int l=0,
         int r=MX-1) {
  if(!has[i]) return NEG;
  ll res = f(tr[i], x);
  if(l == r) return res;
  int m = (l + r) / 2;
  if(x <= m)
    return max(res, query(x, i*2, l, m));
  return max(res, query(x, i*2+1, m+1, r));
}
