// 擴展中國剩餘定理：x ≡ r[i] (mod m[i])
// 模數不需互質，回傳最小非負解，無解回傳 -1
// 需要 ex_gcd；中間值用 __int128 防溢位
using ll = long long;
ll exgcd(ll a, ll b, ll& x, ll& y) {
  if(!b) { x = 1, y = 0; return a; }
  ll g = exgcd(b, a % b, y, x);
  y -= a / b * x;
  return g;
}
ll exCRT(vector<ll> r, vector<ll> m) {
  ll R = r[0] % m[0], M = m[0];
  for(int i=1; i<(int)r.size(); i++) {
    ll x, y, g = exgcd(M, m[i], x, y);
    ll d = ((r[i] - R) % m[i] + m[i]) % m[i];
    if(d % g) return -1;
    ll t = m[i] / g;
    x = (__int128)x * (d / g) % t;
    x = (x + t) % t;
    ll nM = M / g * m[i];
    R = (R + (__int128)x * M) % nM;
    M = nM;
  }
  return (R % M + M) % M;
}
// Lucas：C(n, k) mod p，p 為質數且不太大
// C(n, k) = C(n/p, k/p) * C(n%p, k%p)
ll pw(ll a, ll b, ll p) {
  ll r = 1;
  for(a %= p; b; b >>= 1, a = a * a % p)
    if(b & 1) r = r * a % p;
  return r;
}
ll smallC(ll n, ll k, ll p) { // n, k < p
  if(k < 0 || k > n) return 0;
  ll a = 1, b = 1;
  for(ll i=0; i<k; i++) {
    a = a * ((n - i) % p) % p;
    b = b * ((i + 1) % p) % p;
  }
  return a * pw(b, p - 2, p) % p;
}
ll lucas(ll n, ll k, ll p) {
  if(k == 0) return 1;
  return smallC(n % p, k % p, p)
       * lucas(n / p, k / p, p) % p;
}
