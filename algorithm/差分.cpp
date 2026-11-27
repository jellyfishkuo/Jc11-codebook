// 用途：多次對區間 [l, r] 加 v，最後一次求值
// 差分 b[i] = a[i] - a[i-1]（a[i] =
//   b[0]+...+b[i]）
// 區間 [l, r] 加 v：b[l] += v, b[r+1] -= v
// 最後 b[i] += b[i-1] 做前綴和即得新的 a[]
int a[1000], b[1000]; // a: 原數列, b: 差分數列
int main(){
  int n, l, r, v;
  cin >> n;
  for(int i=1; i<=n; i++){
    cin >> a[i];
    b[i] = a[i] - a[i-1]; //建構差分數列
  }
  cin >> l >> r >> v;
  b[l] += v;
  b[r+1] -= v;
  for(int i=1; i<=n; i++){
    b[i] += b[i-1];
    cout << b[i] << ' ';
  }
}