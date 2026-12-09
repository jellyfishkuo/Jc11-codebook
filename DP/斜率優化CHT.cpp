// 斜率優化 (CHT)：dp[i] = min_j(dp[j] + b[j]*a[i])
// 要求 b[j] 遞減、a[i] 遞增，單調隊列 O(n)
// 直線 y = b[j]*x + dp[j]，詢問 x = a[i]
using ll = long long;
struct Line { ll k, b; ll f(ll x) { return k*x+b; } };
// 交點判斷：l2 是否多餘（求最小值，k 遞減）
bool bad(Line a, Line b, Line c) {
  return (__int128)(c.b-a.b)*(a.k-b.k)
      <= (__int128)(b.b-a.b)*(a.k-c.k);
}
deque<Line> dq;
void add(Line l) {
  while(dq.size() >= 2 &&
        bad(dq[dq.size()-2], dq.back(), l))
    dq.pop_back();
  dq.push_back(l);
}
ll query(ll x) { // x 遞增
  while(dq.size() >= 2 &&
        dq[0].f(x) >= dq[1].f(x)) dq.pop_front();
  return dq[0].f(x);
}
// x 不單調：dq 改 vector，query 用二分搜
// 斜率不單調：用李超線段樹
