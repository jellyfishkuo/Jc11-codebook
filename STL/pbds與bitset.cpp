#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
// order statistics tree（不重複；要重複就存 pair(值, id)）
typedef tree<int, null_type, less<int>, rb_tree_tag,
             tree_order_statistics_node_update> ost;
// ost t; t.insert(x); t.erase(x);
// *t.find_by_order(k)  // 第 k 小 (0-based)
// t.order_of_key(x)    // 小於 x 的個數
// 合併：a.join(b)（值域不相交）
// bitset<N> b; b._Find_first(), b._Find_next(i)
//   b.count(), b.any(), b << k, b >> k, b[i]
// 自訂 hash 防 hack：
// struct H { size_t operator()(ll x) const {
//   static const ll R = chrono::steady_clock::now()
//     .time_since_epoch().count();
//   return x ^ R; } };
// gp_hash_table<ll,int,H> mp;
