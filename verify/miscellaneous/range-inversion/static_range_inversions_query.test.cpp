#define PROBLEM "https://judge.yosupo.jp/problem/static_range_inversions_query"
#include "src/contest/template.hpp"
#include "src/miscellaneous/range-inversion.hpp"

int main(){
    cin.tie(nullptr)->sync_with_stdio(false);
    int n,q;
    cin >> n >> q;
    vector<int> a(n);
    for(auto &x:a)cin >> x;
    RangeInversion ri(a);
    while(q--){
        int l,r;
        cin >> l >> r;
        cout << ri.query(l,r) << "\n";
    }
}
