// 後綴自動機 SAM，O(n) 建構（字元 a~z）
// 每個狀態 = 一群 endpos 相同的子字串
// len: 最長長度, link: 後綴連結
// 不同子字串數 = sum(len[v] - len[link[v]])
const int maxn = 2e6 + 5; // 狀態數 <= 2n
struct SAM {
  int len[maxn], link[maxn], nxt[maxn][26];
  int sz, last;
  void init() {
    sz = 1; last = 0;
    len[0] = 0; link[0] = -1;
    memset(nxt[0], -1, sizeof(nxt[0]));
  }
  void extend(int c) {
    int cur = sz++;
    len[cur] = len[last] + 1;
    memset(nxt[cur], -1, sizeof(nxt[cur]));
    int p = last;
    while(p != -1 && nxt[p][c] == -1)
      nxt[p][c] = cur, p = link[p];
    if(p == -1) link[cur] = 0;
    else {
      int q = nxt[p][c];
      if(len[p] + 1 == len[q]) link[cur] = q;
      else { // 複製 q
        int cl = sz++;
        len[cl] = len[p] + 1;
        copy(nxt[q], nxt[q] + 26, nxt[cl]);
        link[cl] = link[q];
        while(p != -1 && nxt[p][c] == q)
          nxt[p][c] = cl, p = link[p];
        link[q] = link[cur] = cl;
      }
    }
    last = cur;
  }
};
