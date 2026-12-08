#define PROBLEM "https://judge.yosupo.jp/problem/convolution_mod"
#include "src/contest/template.hpp"
#include "src/polynomials/ntt.hpp"

using mint = mint998;

int main(){
    cin.tie(nullptr)->sync_with_stdio(false);
    int n,m;
    cin >> n >> m;
    vector<mint> a(n),b(m);
    for(auto &x:a)cin >> x;
    for(auto &x:b)cin >> x;
    auto c=NTT<mint>::conv(a,b);
    for(int i=0;i<n+m-1;i++)cout << c[i] << " \n"[i==n+m-2];
}
