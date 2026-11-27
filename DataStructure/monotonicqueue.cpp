// 單調隊列：O(n) 求每個長度 k 視窗的最小 / 最大值
// 「如果一個選手比你小還比你強，你就可以退役了」
#define maxn 1000100
int q[maxn], a[maxn];
int n, k;
// 求最小值：維護遞增隊列，隊首即答案
void getmin() {  
  int head=0, tail=0;
  for(int i=1;i<k;i++) {
    while(head<=tail&&a[q[tail]]>=a[i])tail--;
    q[++tail]=i;
  }
  for(int i=k; i<=n;i++) {
    while(head<=tail&&a[q[tail]]>=a[i])tail--;
    q[++tail]=i;
    while(q[head]<=i-k) head++;
    cout<<a[q[head]]<<" ";
  }
  cout<<endl;
}
// 求最大值：同理
void getmax() {  
  int head=0,tail=0;
  for(int i=1;i<k;i++) {
    while(head<=tail&&a[q[tail]]<=a[i])tail--;
    q[++tail]=i;
  }
  for(int i=k;i<=n;i++) {
    while(head<=tail&&a[q[tail]]<=a[i])tail--;
    q[++tail]=i;
    while(q[head]<=i-k) head++;
    cout<<a[q[head]]<<" ";
  }
  cout<<endl;
}