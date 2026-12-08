#define PROBLEM "https://judge.yosupo.jp/problem/static_range_frequency"
#include "src/contest/template.hpp"
#include "src/data-structures/wavelet-matrix.hpp"

int main(){
    cin.tie(nullptr)->sync_with_stdio(false);
    int n,q;
    cin >> n >> q;
    vector<int> a(n);
    for(auto &x:a)cin >> x;
    WaveletMatrix w(a);
    while(q--){
        int l,r,x;
        cin >> l >> r >> x;
        cout << w.count(l,r,x+1).first-w.count(l,r,x).first << "\n";
    }
}
