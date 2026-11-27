// 線段樹：區間加值、區間求和（懶標）
#define MAXN 1000
int data[MAXN]; // 原始資料
int st[4 * MAXN]; // 線段樹
int tag[4 * MAXN]; // 懶標（區間加值）

inline int pull(int l, int r) {
// 依題目改成 sum / max / min
// l, r 是左右子節點的 index
  return st[l] + st[r];
}
void build(int l, int r, int i) {
// 在 [l, r] 建樹，目前節點 index 為 i
  if (l == r) {
    st[i] = data[l];
    return;
  }
  int mid = l + ((r - l) >> 1);
  build(l, mid, i * 2);
  build(mid + 1, r, i * 2 + 1);
  st[i] = pull(i * 2, i * 2 + 1);
}
int qry(int ql, int qr, int l, int r, int i){
// [ql, qr] 查詢區間, [l, r] 目前節點的區間
  if (ql <= l && r <= qr)
    return st[i];
  int mid = l + ((r - l) >> 1);
  if (tag[i]) {
    // 有懶標就先下傳給左右子節點
    st[i * 2] += tag[i] * (mid - l + 1);
    st[i * 2 + 1] += tag[i] * (r - mid);
    tag[i * 2] += tag[i];
    tag[i*2+1] += tag[i];
    tag[i] = 0;
  }
  int sum = 0;
  if (ql <= mid)
    sum+=query(ql, qr, l, mid, i * 2);
  if (qr > mid)
    sum+=query(ql, qr, mid+1, r, i*2+1);
  return sum;
}
void update(
  int ql,int qr,int l,int r,int i,int c) {
// [ql, qr] 修改區間, [l, r] 目前節點的區間
// c 為加上的值
  if (ql <= l && r <= qr) {
    // 求和要乘上區間長度
    st[i] += (r - l + 1) * c;
    tag[i] += c;
    return;
  }
  int mid = l + ((r - l) >> 1);
  if (tag[i] && l != r) {
    // 有懶標就先下傳給左右子節點
    st[i * 2] += tag[i] * (mid - l + 1);
    st[i * 2 + 1] += tag[i] * (r - mid);
    tag[i * 2] += tag[i]; // 下傳到左子節點
    tag[i*2+1] += tag[i]; // 下傳到右子節點
    tag[i] = 0;
  }
  if (ql <= mid)
    update(ql, qr, l, mid, i * 2, c);
  if (qr > mid)
    update(ql, qr, mid+1, r, i*2+1, c);
  st[i] = pull(i * 2, i * 2 + 1);
}
// 區間「改值」而非加值時，
// query / update 裡 tag 與 st 的 += 都改成 =