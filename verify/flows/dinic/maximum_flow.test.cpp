#define PROBLEM "https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=GRL_6_A"
#include "src/contest/template.hpp"
#include "src/flows/dinic.hpp"

int main(){
    cin.tie(nullptr)->sync_with_stdio(false);
    int n,m;
    cin >> n >> m;
    Dinic<ll> d(n,0,n-1);
    for(int i=0;i<m;i++){
        int u,v;
        ll c;
        cin >> u >> v >> c;
        d.add_edge(u,v,c);
    }
    cout << d.flow() << "\n";
}
