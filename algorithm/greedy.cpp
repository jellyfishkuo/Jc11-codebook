// [刪數字] 數字 N(<=10^100) 刪掉 K 位使結果最小
// 解：每次刪最左邊滿足 s[i] > s[i+1] 的 s[i]
//     （高位的影響比低位大）
int main(){
  string s;
  int k;
  cin>>s>>k;
  for(int i=0;i<k;++i){
    if((int)s.size()==0) break;
    int pos =(int)s.size()-1;
    for(int j=0;j<(int)s.size()-1;++j){
      if(s[j]>s[j+1]){
        pos=j;
        break;
      }
    }
    s.erase(pos,1);
  }
  while((int)s.size()>0&&s[0]=='0')
    s.erase(0,1);
  if((int)s.size()) cout<<s<<'\n';
  else cout<<0<<'\n';
}
// [最小區間覆蓋] n 條線段 [Li,Ri]，最少選幾條
//   才能覆蓋 [0,S]
// 解：依左界排序，對目前已覆蓋到的右界 R，
//     在左界 <= R 的線段中選右界最大的接上

// [加熱器] 長度 n 的直線上有數個加熱器，
//   位置 x 的加熱器能加熱 [x-r, x+r]，
//   最少開幾個能加熱整個 [0,n]
// 解：對最左邊還沒加熱的點 a，選能加熱 a 且
//     位置最右邊的加熱器，更新範圍後重複
int main(){
  int n, r;
  int a[1005];
  cin>>n>>r;
  for(int i=1;i<=n;++i) cin>>a[i];
  int i=1,ans=0;
  while(i<=n){
    int R=min(i+r-1,n),L=max(i-r+1,1);
    int nextR=-1;
    for(int j=R;j>=L;--j){
      if(a[j]){
        nextR=j;
        break;
      }
    }
    if(nextR==-1){
      ans=-1;
      break;
    }
    ++ans;
    i=nextR+r;
  }
  cout<<ans<<'\n';
}
// [最多不重疊區間] n 條線段 [Li,Ri]，最多選幾條
//   互不重疊（頭尾可相接）
// 解：依右界排序，能選就選
struct Line{
  int L,R;
  bool operator<(const Line &rhs)const{
    return R<rhs.R;
  }
};
int main(){
  int t;
  cin>>t;
  Line a[30];
  while(t--){
    int n=0;
    while(cin>>a[n].L>>a[n].R,
        a[n].L||a[n].R)
      ++n;
    sort(a,a+n);
    int ans=1,R=a[0].R;
    for(int i=1;i<n;i++){
      if(a[i].L>=R){
        ++ans;
        R=a[i].R;
      }
    }
    cout<<ans<<'\n';
  }
}
// [最小化最大延遲] N 項工作，耗時 Ti、期限 Di，
//   完成時間 Fi，延遲 Li = max(0, Fi - Di)，
//   排順序使 max(Li) 最小
// 解：依期限由早到晚做
struct Work{
  int t, d;
  bool operator<(const Work &rhs)const{
    return d<rhs.d;
  }
};
int main(){
  int n;
  Work a[10000];
  cin>>n;
  for(int i=0;i<n;++i)
    cin>>a[i].t>>a[i].d;
  sort(a,a+n);
  int maxL=0,sumT=0;
  for(int i=0;i<n;++i){
    sumT+=a[i].t;
    maxL=max(maxL,sumT-a[i].d);
  }
  cout<<maxL<<'\n';
}
// [最少延遲數量] N 項工作，耗時 Ti、期限 Di，
//   排順序使逾期的工作數最少
// 解（Moore-Hodgson）：依期限排序依序加入，
//   一旦逾期，就移除已選中耗時最長的工作
// 變形 [疊烏龜]：已知重量和可承受重量，最多疊幾隻
//   耗時 -> 重量，期限 -> 可承受重量
struct Work{
  int t, d;
  bool operator<(const Work &rhs)const{
    return d<rhs.d;
  }
};
int main(){
  int n=0;
  Work a[10000];
  priority_queue<int> pq;
  while(cin>>a[n].t>>a[n].d)
    ++n;
  sort(a,a+n);
  int sumT=0,ans=n;
  for(int i=0;i<n;++i){
    pq.push(a[i].t);
    sumT+=a[i].t;
    if(a[i].d<sumT){
      int x=pq.top();
      pq.pop();
      sumT-=x;
      --ans;
    }
  }
  cout<<ans<<'\n';
}
// [任務調度] N 項工作，耗時 Ti、期限 Di，
//   逾期罰 pi，求最小總懲罰
// 解：依懲罰由大到小，依序嘗試放在
//   Di-Ti+1, Di-Ti, ..., 0，有空就放，否則延後
// 變形：期限內完成得 ai 獎勵，求最大總獎勵
//   -> 改成依獎勵由大到小（下方程式碼）
struct Work{
  int d,p;
  bool operator<(const Work &rhs)const{
    return p>rhs.p;
  }
};
int main(){
  int n;
  Work a[100005];
  bitset<100005> ok;
  while(cin>>n){
    ok.reset();
    for(int i=0;i<n;++i)
      cin>>a[i].d>>a[i].p;
    sort(a,a+n);
    int ans=0;
    for(int i=0;i<n;++i){
      int j=a[i].d;
      while(j--)
        if(!ok[j]){
          ans+=a[i].p;
          ok[j]=true;
          break;
        }
    }
    cout<<ans<<'\n';
  }
}
