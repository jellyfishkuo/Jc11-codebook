// BIT（樹狀數組），index 0-based
// 單點修改、前綴和
//   O(log n)
template <class T> class BIT {
private:
  int size;
  vector<T> bit;
  vector<T> arr;

public:
  BIT(int sz=0):
    size(sz), bit(sz+1), arr(sz) {}

  // 把 idx 的值設為 val
  void set(int idx, T val) {
    add(idx, val - arr[idx]);
  }

  // idx 的值加上 val
  void add(int idx, T val) {
    arr[idx] += val;
    for (++idx; idx<=size; idx+=(idx & -idx))
      bit[idx] += val;
  }

  // 回傳 [0, idx] 的總和
  T pre_sum(int idx) {
    T total = 0;
    for (++idx; idx>0; idx-=(idx & -idx))
      total += bit[idx];
    return total;
  }
};
