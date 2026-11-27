// 字串 Hash：O(n) 預處理，O(1) 取子字串
// 雙模數防碰撞；get(l, r) 取 s[l..r] 0-based
using ll = long long;
const ll M1 = 1e9 + 7, M2 = 998244353;
const ll B = 131;
struct Hash {
  vector<ll> h1, h2, p1, p2;
  Hash(const string& s) {
    int n = s.size();
    h1.assign(n + 1, 0); h2 = h1;
    p1.assign(n + 1, 1); p2 = p1;
    for(int i=0; i<n; i++) {
      h1[i+1] = (h1[i] * B + s[i]) % M1;
      h2[i+1] = (h2[i] * B + s[i]) % M2;
      p1[i+1] = p1[i] * B % M1;
      p2[i+1] = p2[i] * B % M2;
    }
  }
  pair<ll, ll> get(int l, int r) {
    int len = r - l + 1;
    ll a = (h1[r+1] - h1[l] * p1[len]) % M1;
    ll b = (h2[r+1] - h2[l] * p2[len]) % M2;
    return {(a + M1) % M1, (b + M2) % M2};
  }
};
