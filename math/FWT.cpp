// FWT：位元卷積 c[k] = sum_{i op j = k} a[i]*b[j]
// n 為 2 的冪，O(n log n)，op 為 xor / or / and
// 用法：fwt(a,0), fwt(b,0), 逐項相乘, fwt(c,1)
using ll = long long;
const ll MOD = 998244353, I2 = (MOD + 1) / 2;
void fwt(vector<ll>& a, int inv, int type) { // type 0:xor 1:or 2:and
  int n = a.size();
  for(int len = 1; len < n; len <<= 1)
    for(int i = 0; i < n; i += len << 1)
      for(int j = i; j < i + len; j++) {
        ll x = a[j], y = a[j+len];
        if(type == 0) {
          a[j] = (x + y) % MOD;
          a[j+len] = (x - y + MOD) % MOD;
          if(inv) a[j] = a[j] * I2 % MOD,
                  a[j+len] = a[j+len] * I2 % MOD;
        } else if(type == 1) {
          a[j+len] = inv ? (y - x + MOD) % MOD : (x + y) % MOD;
        } else {
          a[j] = inv ? (x - y + MOD) % MOD : (x + y) % MOD;
        }
      }
}
