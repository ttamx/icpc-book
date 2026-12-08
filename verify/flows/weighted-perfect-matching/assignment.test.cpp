#define PROBLEM "https://judge.yosupo.jp/problem/assignment"
#include "src/contest/template.hpp"
#include "src/flows/weighted-perfect-matching.hpp"

int main(){
    cin.tie(nullptr)->sync_with_stdio(false);
    int n;
    cin >> n;
    vector<vector<ll>> a(n,vector<ll>(n));
    for(auto &r:a)for(auto &x:r)cin >> x;
    auto [cost,match]=weighted_perfect_matching(a);
    cout << cost << "\n";
    for(int i=0;i<n;i++)cout << match[i] << " \n"[i+1==n];
}
