// Miller-Rabin：long long 內確定性質數測試
// Pollard Rho：質因數分解，期望 O(n^(1/4))
using ll = long long;
ll mul(ll a, ll b, ll m) {
  return (__int128)a * b % m;
}
ll pw(ll a, ll b, ll m) {
  ll r = 1;
  for(a %= m; b; b >>= 1, a = mul(a, a, m))
    if(b & 1) r = mul(r, a, m);
  return r;
}
bool isPrime(ll n) {
  if(n < 2) return false;
  for(ll p : {2,3,5,7,11,13,17,19,
      23,29,31,37})
    if(n % p == 0) return n == p;
  ll d = n - 1; int s = 0;
  while(d % 2 == 0) d /= 2, s++;
  for(ll a : {2, 325, 9375, 28178, 450775,
              9780504, 1795265022}) {
    ll x = pw(a, d, n);
    if(x == 0 || x == 1 || x ==
        n-1) continue;
    bool ok = false;
    for(int i=1; i<s && !ok; i++) {
      x = mul(x, x, n);
      if(x == n - 1) ok = true;
    }
    if(!ok) return false;
  }
  return true;
}
mt19937_64 rng(114514);
ll rho(ll n) { // 回傳 n 的一個非平凡因數
  if(n % 2 == 0) return 2;
  while(true) {
    ll c = rng() % (n - 1) + 1;
    ll x = rng() % n, y = x, d = 1;
    auto f = [&](ll v) {
      return (mul(v, v, n) + c) % n;
    };
    while(d == 1) {
      x = f(x); y = f(f(y));
      d = __gcd(abs(x - y), n);
    }
    if(d != n) return d;
  }
}
// 分解 n，質因數放進 fs（未排序）
void factor(ll n, vector<ll>& fs) {
  if(n == 1) return;
  if(isPrime(n)) {
    fs.push_back(n);
    return;
  }
  ll d = rho(n);
  factor(d, fs); factor(n / d, fs);
}
