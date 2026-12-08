#define PROBLEM "https://judge.yosupo.jp/problem/min_plus_convolution_convex_arbitrary"
#include "src/contest/template.hpp"
#include "src/convolution/max-plus-convolution.hpp"

int main(){
    cin.tie(nullptr)->sync_with_stdio(false);
    int n,m;
    cin >> n >> m;
    vector<ll> a(n),b(m); // a convex -> -a concave
    for(auto &x:a)cin >> x,x=-x;
    for(auto &x:b)cin >> x,x=-x;
    auto c=max_plus_convolution_arbitary_convex(b,a);
    for(int i=0;i<n+m-1;i++)cout << -c[i] << " \n"[i==n+m-2];
}
