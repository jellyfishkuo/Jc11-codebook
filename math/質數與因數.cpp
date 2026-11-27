// 歐拉篩（線性篩）O(n)
#define MAXN 47000 // sqrt(2^31) = 46340...
bool isPrime[MAXN];
int p[MAXN];
int pSize=0;
void getPrimes(){
  memset(isPrime,true,sizeof(isPrime));
  isPrime[0]=isPrime[1]=false;
  for(int i=2;i<MAXN;i++){
    if(isPrime[i]) p[pSize++]=i;
    for(int j=0;j<pSize&&i*p[j]<=MAXN;++j){
      isPrime[i*p[j]]=false;
      if(i%p[j]==0) break;
    }
  }
}
// 題目：整數 N 最少能拆成幾個質數的和
// N 是質數            -> 1
// N 是偶數 (N != 2)   -> 2 (強哥德巴赫猜想)
// N 是奇數且 N-2 是質數 -> 2 (2 + 質數)
// 其他                -> 3 (弱哥德巴赫猜想)
bool isPrime(int n){
  for(int i=2;i<n;++i){
    if(i*i>n) return true;
    if(n%i==0) return false;
  }
  return true;
}
int main(){
  int n;
  cin>>n;
  if(isPrime(n)) cout<<"1\n";
  else if(n%2==0||isPrime(n-2)) cout<<"2\n";
  else cout<<"3\n";
}
