// XOR 線性基：O(log C) 插入/查詢
using ll = long long;
struct Basis {
  ll b[60] = {}; // b[i] 的最高位是 i
  bool ins(ll x) {
    for(int i = 59; i >= 0; i--) if(x >> i & 1) {
      if(!b[i]) { b[i] = x; return true; }
      x ^= b[i];
    }
    return false; // x 已可由現有基表示
  }
  bool has(ll x) { // x 是否能被表示
    for(int i = 59; i >= 0; i--)
      if(x >> i & 1) { if(!b[i]) return false; x ^= b[i]; }
    return true;
  }
  ll mx() { // 最大異或值
    ll r = 0;
    for(int i = 59; i >= 0; i--)
      if((r ^ b[i]) > r) r ^= b[i];
    return r;
  }
};
// 第 k 小：先把 b 化為簡化形（每個最高位只在自己出現），
// 取出非零的 b 由小到大，k-1 的第 j 位為 1 就 xor 第 j 個
// 基的大小 = 2^rank，包含 0；k 超過就不存在
