#define PROBLEM "https://judge.yosupo.jp/problem/pow_of_formal_power_series"
#include "src/contest/template.hpp"
#include "src/polynomials/formal-power-series.hpp"

using mint = mint998;
using FPS = FormalPowerSeries<mint>;

int main(){
    cin.tie(nullptr)->sync_with_stdio(false);
    int n;
    ll m;
    cin >> n >> m;
    FPS a(n);
    for(auto &x:a)cin >> x;
    auto b=a.pow(m);
    for(int i=0;i<n;i++)cout << b[i] << " \n"[i==n-1];
}
