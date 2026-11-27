// NTT 多項式乘法 O(n log n)
// MOD = 998244353 = 119 * 2^23 + 1，原根 3
// 真實係數 < MOD 時結果等於一般乘法
using ll = long long;
const ll MOD = 998244353, G = 3;
ll qpow(ll a, ll b) {
  ll r = 1;
  for(a %= MOD; b; b >>= 1, a = a * a % MOD)
    if(b & 1) r = r * a % MOD;
  return r;
}
void ntt(vector<ll>& a, bool inv) {
  int n = a.size();
  for(int i=1, j=0; i<n; i++) { // 位元反轉
    for(int k=n>>1; (j^=k) < k; k>>=1);
    if(i < j) swap(a[i], a[j]);
  }
  for(int len=2; len<=n; len<<=1) {
    ll w = qpow(G, (MOD - 1) / len);
    if(inv) w = qpow(w, MOD - 2);
    int h = len / 2;
    for(int i=0; i<n; i+=len) {
      ll wn = 1;
      for(int j=0; j<h; j++) {
        ll u = a[i+j];
        ll v = a[i+j+h] * wn % MOD;
        a[i+j] = (u + v) % MOD;
        a[i+j+h] = (u - v + MOD) % MOD;
        wn = wn * w % MOD;
      }
    }
  }
  if(inv) {
    ll ni = qpow(n, MOD - 2);
    for(ll& x : a) x = x * ni % MOD;
  }
}
vector<ll> mul(vector<ll> a, vector<ll> b) {
  int sz = a.size() + b.size() - 1, n = 1;
  while(n < sz) n <<= 1;
  a.resize(n); b.resize(n);
  ntt(a, 0); ntt(b, 0);
  for(int i=0; i<n; i++)
    a[i] = a[i] * b[i] % MOD;
  ntt(a, 1);
  a.resize(sz);
  return a;
}
