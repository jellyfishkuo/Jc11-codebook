// 公平組合遊戲（兩人輪流、無法移動者輸、局面有限）
// 必敗態 P：SG = 0；必勝態 N：SG != 0
// mex(S) = S 中沒出現過的最小非負整數
// SG(x) = mex{ SG(y) | x 可一步走到 y }
// 流程：每個子遊戲各自算 SG，全部 xor 起來，
//       結果不為 0 先手必勝，為 0 先手必敗
// 一堆 Nim：SG(n) = n；Nim 全部 xor = 0 即必敗
// 每次可取 s 集合中的數量：用下面的 sg 遞推
int sg[N]; // N 為最大狀態值
void build(vector<int> s) { // s: 一次可取的數量
  sg[0] = 0;
  for(int x = 1; x < N; x++) {
    set<int> seen;
    for(int d : s) if(x >= d) seen.insert(sg[x-d]);
    int m = 0;
    while(seen.count(m)) m++; // mex
    sg[x] = m;
  }
}
// 取石子、可拆成兩堆等：把「走到的 y」改為
// 「SG(a) ^ SG(b)」（多個子遊戲的合併狀態）
