---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: src/contest/template.hpp
    title: src/contest/template.hpp
  - icon: ':heavy_check_mark:'
    path: src/flows/min-cost-flow.hpp
    title: src/flows/min-cost-flow.hpp
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=GRL_6_B
    links:
    - https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=GRL_6_B
  bundledCode: "#line 1 \"verify/flows/min-cost-flow/min_cost_flow.test.cpp\"\n#define\
    \ PROBLEM \"https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=GRL_6_B\"\
    \n#line 2 \"src/contest/template.hpp\"\n#include<bits/stdc++.h>\n#include<ext/pb_ds/assoc_container.hpp>\n\
    #include<ext/pb_ds/tree_policy.hpp>\n \nusing namespace std;\nusing namespace\
    \ __gnu_pbds;\n\n#define pb push_back\n#define eb emplace_back\n\n#define ALL(a)\
    \ a.begin(),a.end()\n#define RALL(a) a.rbegin(),a.rend()\n#define SORT(a) sort(ALL(a))\n\
    #define RSORT(a) sort(RALL(a))\n#define REV(a) reverse(ALL(a))\n#define UNI(a)\
    \ a.erase(unique(ALL(a)),a.end())\n#define SZ(a) (int)(a.size())\n#define LB(a,x)\
    \ (int)(lower_bound(ALL(a),x)-a.begin())\n#define UB(a,x) (int)(upper_bound(ALL(a),x)-a.begin())\n\
    #define MIN(a) *min_element(ALL(a))\n#define MAX(a) *max_element(ALL(a))\n\nusing\
    \ ll = long long;\nusing db = long double;\nusing i128 = __int128_t;\nusing u32\
    \ = uint32_t;\nusing u64 = uint64_t;\n\nconst int INF=INT_MAX/2;\nconst ll LINF=LLONG_MAX/4;\n\
    const db DINF=numeric_limits<db>::infinity();\nconst int MOD=998244353;\nconst\
    \ int MOD2=1000000007;\nconst db EPS=1e-9;\nconst db PI=acos(db(-1));\n\ntemplate<class\
    \ T>\nusing PQ = priority_queue<T,vector<T>,greater<T>>;\n\ntemplate<class T,class\
    \ U>\nbool chmin(T &a,U b){return b<a?a=b,1:0;}\ntemplate<class T,class U>\nbool\
    \ chmax(T &a,U b){return a<b?a=b,1:0;}\ntemplate<class T,class U>\nT SUM(const\
    \ U &a){return accumulate(ALL(a),T{});}\n\ntemplate<class T>\nusing ordered_set\
    \ = tree<T,null_type,less<T>,rb_tree_tag,\n    tree_order_statistics_node_update>;\n\
    \nll seed=chrono::steady_clock::now().time_since_epoch().count();\nmt19937 rng(seed);\n\
    mt19937_64 rng64(seed);\n#line 2 \"src/flows/min-cost-flow.hpp\"\n\n/**\n * Author:\
    \ Teetat T.\n * Date: 2024-03-31\n * Description: Minimum-cost maximum flow (successive\
    \ shortest\n * paths, Dijkstra with potentials; Bellman-Ford initializes the\n\
    \ * potentials if there are negative costs). No negative cycles.\n * Time: $O(FE\\\
    log{V})$ where $F$ is max flow.\n */\n\ntemplate<class F,class C>\nstruct MinCostFlow{\n\
    \    struct Edge{\n        int to;F flow,cap;C cost;\n        F getcap(){return\
    \ cap-flow;}\n    };\n    int n;\n    vector<Edge> e;\n    vector<vector<int>>\
    \ adj;\n    vector<C> pot,dist;\n    vector<int> pre;\n    bool neg;\n    const\
    \ F FINF=numeric_limits<F>::max()/2;\n    const C CINF=numeric_limits<C>::max()/2;\n\
    \    MinCostFlow(){}\n    MinCostFlow(int _n){init(_n);}\n    void init(int _n){n=_n,neg=0,e.clear(),adj.assign(n,{});}\n\
    \    void addEdge(int u,int v,F cap,C cost){\n        adj[u].pb(SZ(e)),e.pb({v,0,cap,cost});\n\
    \        adj[v].pb(SZ(e)),e.pb({u,0,0,-cost});\n        if(cost<0)neg=true;\n\
    \    }\n    bool dijkstra(int s,int t){\n        using P = pair<C,int>;\n    \
    \    dist.assign(n,CINF),pre.assign(n,-1);\n        PQ<P> pq;\n        dist[s]=0,pq.emplace(0,s);\n\
    \        while(!pq.empty()){\n            auto [d,u]=pq.top();pq.pop();\n    \
    \        if(dist[u]<d)continue;\n            for(int i:adj[u]){\n            \
    \    C nd=d+pot[u]-pot[e[i].to]+e[i].cost;\n                if(e[i].getcap()>0&&chmin(dist[e[i].to],nd))\n\
    \                    pre[e[i].to]=i,pq.emplace(nd,e[i].to);\n            }\n \
    \       }\n        return dist[t]<CINF;\n    }\n    pair<F,C> flow(int s,int t){\n\
    \        F flow=0;C cost=0;\n        pot.assign(n,0);\n        if(neg)for(int\
    \ k=0;k<n;k++)for(int i=0;i<SZ(e);i++)\n            if(int u=e[i^1].to,v=e[i].to;e[i].getcap()>0)\n\
    \                pot[v]=min(pot[v],pot[u]+e[i].cost);\n        while(dijkstra(s,t)){\n\
    \            for(int i=0;i<n;i++)pot[i]+=dist[i]<CINF?dist[i]:0;\n           \
    \ F aug=FINF;\n            for(int u=t;u!=s;u=e[pre[u]^1].to)\n              \
    \  aug=min(aug,e[pre[u]].getcap());\n            for(int u=t;u!=s;u=e[pre[u]^1].to)\n\
    \                e[pre[u]].flow+=aug,e[pre[u]^1].flow-=aug;\n            flow+=aug,cost+=aug*(pot[t]-pot[s]);\n\
    \        }\n        return {flow,cost};\n    }\n};\n#line 4 \"verify/flows/min-cost-flow/min_cost_flow.test.cpp\"\
    \n\nint main(){\n    cin.tie(nullptr)->sync_with_stdio(false);\n    int n,m,f;\n\
    \    cin >> n >> m >> f;\n    MinCostFlow<ll,ll> mcf(n+1); // node n: source limited\
    \ to f\n    mcf.addEdge(n,0,f,0);\n    for(int i=0;i<m;i++){\n        int u,v;\n\
    \        ll c,d;\n        cin >> u >> v >> c >> d;\n        mcf.addEdge(u,v,c,d);\n\
    \    }\n    auto [flow,cost]=mcf.flow(n,n-1);\n    cout << (flow<f?-1:cost) <<\
    \ \"\\n\";\n}\n"
  code: "#define PROBLEM \"https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=GRL_6_B\"\
    \n#include \"src/contest/template.hpp\"\n#include \"src/flows/min-cost-flow.hpp\"\
    \n\nint main(){\n    cin.tie(nullptr)->sync_with_stdio(false);\n    int n,m,f;\n\
    \    cin >> n >> m >> f;\n    MinCostFlow<ll,ll> mcf(n+1); // node n: source limited\
    \ to f\n    mcf.addEdge(n,0,f,0);\n    for(int i=0;i<m;i++){\n        int u,v;\n\
    \        ll c,d;\n        cin >> u >> v >> c >> d;\n        mcf.addEdge(u,v,c,d);\n\
    \    }\n    auto [flow,cost]=mcf.flow(n,n-1);\n    cout << (flow<f?-1:cost) <<\
    \ \"\\n\";\n}\n"
  dependsOn:
  - src/contest/template.hpp
  - src/flows/min-cost-flow.hpp
  isVerificationFile: true
  path: verify/flows/min-cost-flow/min_cost_flow.test.cpp
  requiredBy: []
  timestamp: '2026-12-09 00:06:27+07:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/flows/min-cost-flow/min_cost_flow.test.cpp
layout: document
redirect_from:
- /verify/verify/flows/min-cost-flow/min_cost_flow.test.cpp
- /verify/verify/flows/min-cost-flow/min_cost_flow.test.cpp.html
title: verify/flows/min-cost-flow/min_cost_flow.test.cpp
---
