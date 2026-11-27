// 康托展開: 排列 p(1~n) -> 排名(0-based)
// rank=sum cnt_i*(n-1-i)!, cnt_i=右邊較小數
using ll = long long; // n>20 會溢位, 改用 mod
ll cantor(vector<int>& p) {
  int n = p.size(); ll res = 0;
  vector<int> bit(n + 1);
  vector<ll> f(n + 1, 1);
  for(int i=1; i<=n; i++) f[i] = f[i-1] * i;
  for(int i=n-1; i>=0; i--) { // O(nlogn)
    int cnt = 0;
    for(int x=p[i]-1; x; x-=x&-x)
      cnt += bit[x];
    for(int x=p[i]; x<=n; x+=x&-x) bit[x]++;
    res += cnt * f[n-1-i];
  }
  return res;
}
// 逆康托展開: 排名 k(0-based) -> 排列, O(n^2)
vector<int> inv_cantor(int n, ll k) {
  vector<ll> f(n + 1, 1);
  for(int i=1; i<=n; i++) f[i] = f[i-1] * i;
  vector<int> rest, p;
  for(int i=1; i<=n; i++) rest.push_back(i);
  for(int i=n-1; i>=0; i--) {
    int t = k / f[i]; k %= f[i];
    p.push_back(rest[t]);
    rest.erase(rest.begin() + t);
  }
  return p;
}
