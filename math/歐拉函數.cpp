// phi(n)：[1, n] 中與 n 互質的正整數個數
// 降冪：x >= phi(M) 時
//   a^x ≡ a^(x % phi(M) + phi(M)) (mod M)
int phi(){
  int ans=n;
  for(int i=2;i*i<=n;i++)
    if(n%i==0){
      ans=ans-ans/i;
      while(n%i==0) n/=i;
    }
  if(n>1) ans=ans-ans/n;
  return ans;
}
