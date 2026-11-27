// 區間 [l, r]；check(x) 為 false 記 '.'，true
//   記 'o'
// .....oooooo 找第一個 o（符合條件的最小值）
int bsearch(int l, int r) {
  while (l < r) {
    int mid = (l + r) >> 1;
    if (check(mid)) r = mid;
    else l = mid + 1;
  }
  return l;
}

// oooooo..... 找最後一個 o（符合條件的最大值）
int bsearch(int l, int r) {
  while (l < r) {
    int mid = (l + r + 1) >> 1;
    if (check(mid)) l = mid;
    else r = mid - 1;
  }
  return l;
}
