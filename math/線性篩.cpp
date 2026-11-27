// 線性篩 O(n)：質數、歐拉函數 phi、莫比烏斯 mu
const int N = 1e7 + 5;
int phi[N], mu[N];
vector<int> pr;
bool comp[N];
void sieve(int n) {
  phi[1] = mu[1] = 1;
  for(int i=2; i<=n; i++) {
    if(!comp[i]) {
      pr.push_back(i);
      phi[i] = i - 1; mu[i] = -1;
    }
    for(int p : pr) {
      if((long long)i * p > n) break;
      comp[i * p] = true;
      if(i % p == 0) { // p 是 i 的最小質因數
        phi[i * p] = phi[i] * p;
        mu[i * p] = 0;
        break;
      }
      phi[i * p] = phi[i] * (p - 1);
      mu[i * p] = -mu[i];
    }
  }
}
