#define PROBLEM "https://judge.yosupo.jp/problem/convolution_mod_1000000007"
#include "src/contest/template.hpp"
#include "src/polynomials/fft.hpp"

int main(){
    cin.tie(nullptr)->sync_with_stdio(false);
    int n,m;
    cin >> n >> m;
    vector<ll> a(n),b(m);
    for(auto &x:a)cin >> x;
    for(auto &x:b)cin >> x;
    auto c=FFT<ll,1000000007>::convMod(a,b);
    for(int i=0;i<n+m-1;i++)cout << c[i] << " \n"[i==n+m-2];
}
