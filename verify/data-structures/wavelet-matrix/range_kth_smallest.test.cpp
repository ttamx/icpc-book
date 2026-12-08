#define PROBLEM "https://judge.yosupo.jp/problem/range_kth_smallest"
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
        int l,r,k;
        cin >> l >> r >> k;
        cout << w.kth(l,r,k).first << "\n";
    }
}
