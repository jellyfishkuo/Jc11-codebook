// 題意：給定 B, N, P，求 L 使 B^L ≡ N (mod P)
// 想法：令 m = ceil(√P)，L = x*m + y
//   B^(xm+y) ≡ N  =>  B^y ≡ N * (B^-m)^x
// 小步：先存 B^0 ~ B^(m-1) 到 map
// 大步：枚舉 x，查 N*(B^-m)^x 是否在 map 中
// 複雜度 O(√P log √P)，用 unordered_map 為
//   O(√P)
// 回傳最小的 L，無解回傳 -1（P 需為質數）
using LL = long long;
LL B, N, P;
LL fpow(LL a, LL b, LL c){
  LL res=1;
  for(;b;b >>=1){
    if(b&1) res=(res*a)%c;
    a=(a*a)%c;
  }
  return res;
}
LL BSGS(LL a,LL b,LL p){
  a%=p,b%=p;
  if(a==0) return b==0?1:-1;
  if(b==1) return 0;
  map<LL, LL> tb;
  LL sq=ceil(sqrt(p-1));
  LL inv=fpow(a,p-sq-1,p);
  tb[1]=sq;
  for(LL i=1,tmp=1;i<sq;++i){
    tmp=(tmp*a)%p;
    if(!tb.count(tmp)) tb[tmp]=i;
  }
  for(LL i=0;i<sq;++i){
    if(tb.count(b)){
      LL res=tb[b];
      return i*sq+(res==sq?0:res);
    }
    b=(b*inv)%p;
  }
  return -1;
}
int main(){
  IOS;   // 輸入優化
  while(cin>>P>>B>>N){
    LL ans=BSGS(B,N,P);
    if(ans==-1) cout<<"no solution\n";
    else cout<<ans<<'\n';
  }
}
