#define PROBLEM "https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=GRL_6_B"
#include "src/contest/template.hpp"
#include "src/flows/min-cost-flow.hpp"

int main(){
    cin.tie(nullptr)->sync_with_stdio(false);
    int n,m,f;
    cin >> n >> m >> f;
    MinCostFlow<ll,ll> mcf(n+1); // node n: source limited to f
    mcf.addEdge(n,0,f,0);
    for(int i=0;i<m;i++){
        int u,v;
        ll c,d;
        cin >> u >> v >> c >> d;
        mcf.addEdge(u,v,c,d);
    }
    auto [flow,cost]=mcf.flow(n,n-1);
    cout << (flow<f?-1:cost) << "\n";
}
