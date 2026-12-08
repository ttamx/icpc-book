#define PROBLEM "https://judge.yosupo.jp/problem/bitwise_and_convolution"
#include "src/contest/template.hpp"
#include "src/number-theory/modint.hpp"
#include "src/convolution/bitwise-conv.hpp"

using mint = mint998;

int main(){
    cin.tie(nullptr)->sync_with_stdio(false);
    int n;
    cin >> n;
    vector<mint> a(1<<n),b(1<<n);
    for(auto &x:a)cin >> x;
    for(auto &x:b)cin >> x;
    auto c=and_conv(a,b);
    for(int i=0;i<(1<<n);i++)cout << c[i] << " \n"[i+1==(1<<n)];
}
