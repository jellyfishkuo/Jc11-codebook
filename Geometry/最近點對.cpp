// 最近點對 O(n log n)，回傳最近距離的平方
// 依 x 排序後分治，合併時只看中線附近的帶狀區
using ll = long long;
using P = pair<ll, ll>;
ll sq(ll x) { return x * x; }
ll d2(P a, P b) {
  return sq(a.first - b.first)
       + sq(a.second - b.second);
}
// 處理 p[l, r)，回傳後 p[l, r) 依 y 排序
ll rec(vector<P>& p, int l, int r) {
  if(r - l <= 3) {
    ll res = LLONG_MAX;
    for(int i=l; i<r; i++)
      for(int j=i+1; j<r; j++)
        res = min(res, d2(p[i], p[j]));
    sort(p.begin() + l, p.begin() + r,
      [](P a, P b) {
        return a.second < b.second; });
    return res;
  }
  int m = (l + r) / 2;
  ll mx = p[m].first;
  ll res = min(rec(p, l, m), rec(p, m, r));
  // 兩半已依 y 排序，合併成依 y 排序
  inplace_merge(p.begin() + l, p.begin() + m,
    p.begin() + r,
    [](P a, P b) {
      return a.second < b.second; });
  vector<P> s;
  for(int i=l; i<r; i++) {
    if(sq(p[i].first - mx) >= res) continue;
    for(int j=(int)s.size()-1; j>=0; j--) {
      ll dy = p[i].second - s[j].second;
      if(dy * dy >= res)
        break;
      res = min(res, d2(p[i], s[j]));
    }
    s.push_back(p[i]);
  }
  return res;
}
ll closest(vector<P> p) { // p.size() >= 2
  sort(p.begin(), p.end());
  return rec(p, 0, p.size());
}
