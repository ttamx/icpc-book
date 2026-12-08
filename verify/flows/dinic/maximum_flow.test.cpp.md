---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: src/contest/template.hpp
    title: src/contest/template.hpp
  - icon: ':heavy_check_mark:'
    path: src/flows/dinic.hpp
    title: src/flows/dinic.hpp
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=GRL_6_A
    links:
    - https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=GRL_6_A
  bundledCode: "#line 1 \"verify/flows/dinic/maximum_flow.test.cpp\"\n#define PROBLEM\
    \ \"https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=GRL_6_A\"\n#line\
    \ 2 \"src/contest/template.hpp\"\n#include<bits/stdc++.h>\n#include<ext/pb_ds/assoc_container.hpp>\n\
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
    mt19937_64 rng64(seed);\n#line 2 \"src/flows/dinic.hpp\"\n\n/**\n * Author: Teetat\
    \ T.\n * Date: 2024-07-15\n * Description: Dinic's Algorithm for finding the maximum\
    \ flow.\n * cut() returns the flow and res[i]=1 iff i is on the sink side.\n *\
    \ Time: $O(V^2E)$ in general, $O(VE\\log U)$ with scaling\n * where $U$ is the\
    \ maximum capacity.\n */\n\ntemplate<class T,bool directed=true,bool scaling=true>\n\
    struct Dinic{\n    static constexpr T INF=numeric_limits<T>::max()/2;\n    struct\
    \ Edge{\n        int to;T flow,cap;\n        T remain(){return cap-flow;}\n  \
    \  };\n    int n,s,t;T U;\n    vector<Edge> e;\n    vector<vector<int>> g;\n \
    \   vector<int> ptr,lv;\n    bool calculated;T max_flow;\n    Dinic(){}\n    Dinic(int\
    \ n,int s,int t){init(n,s,t);}\n    void init(int _n,int _s,int _t){\n       \
    \ n=_n,s=_s,t=_t,U=0,calculated=false;\n        e.clear(),g.assign(n,{});\n  \
    \  }\n    void add_edge(int from,int to,T cap){\n        assert(0<=from&&from<n&&0<=to&&to<n);\n\
    \        g[from].pb(SZ(e)),e.pb({to,0,cap});\n        g[to].pb(SZ(e)),e.pb({from,0,directed?0:cap});\n\
    \        U=max(U,cap);\n    }\n    bool bfs(T scale){\n        lv.assign(n,-1),lv[s]=0;\n\
    \        vector<int> q{s};\n        for(int i=0;i<SZ(q);i++)for(int j:g[q[i]]){\n\
    \            int v=e[j].to;\n            if(lv[v]==-1&&e[j].remain()>=scale)\n\
    \                lv[v]=lv[q[i]]+1,q.pb(v);\n        }\n        return lv[t]!=-1;\n\
    \    }\n    T dfs(int u,int t,T f){\n        if(u==t||f==0)return f;\n       \
    \ for(int &i=ptr[u];i<SZ(g[u]);i++){\n            int j=g[u][i],v=e[j].to;\n \
    \           if(lv[v]!=lv[u]+1)continue;\n            T r=dfs(v,t,min(f,e[j].remain()));\n\
    \            if(r>0)return e[j].flow+=r,e[j^1].flow-=r,r;\n        }\n       \
    \ return 0;\n    }\n    T flow(){\n        if(calculated)return max_flow;\n  \
    \      calculated=true,max_flow=0;\n        T scale=scaling&&U?1LL<<(63-__builtin_clzll(U)):1LL;\n\
    \        for(;scale>0;scale>>=1)while(bfs(scale)){\n            ptr.assign(n,0);\n\
    \            while(T f=dfs(s,t,INF))max_flow+=f;\n        }\n        return max_flow;\n\
    \    }\n    pair<T,vector<int>> cut(){\n        flow();\n        vector<int> res(n);\n\
    \        for(int i=0;i<n;i++)res[i]=lv[i]==-1;\n        return {max_flow,res};\n\
    \    }\n};\n#line 4 \"verify/flows/dinic/maximum_flow.test.cpp\"\n\nint main(){\n\
    \    cin.tie(nullptr)->sync_with_stdio(false);\n    int n,m;\n    cin >> n >>\
    \ m;\n    Dinic<ll> d(n,0,n-1);\n    for(int i=0;i<m;i++){\n        int u,v;\n\
    \        ll c;\n        cin >> u >> v >> c;\n        d.add_edge(u,v,c);\n    }\n\
    \    cout << d.flow() << \"\\n\";\n}\n"
  code: "#define PROBLEM \"https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=GRL_6_A\"\
    \n#include \"src/contest/template.hpp\"\n#include \"src/flows/dinic.hpp\"\n\n\
    int main(){\n    cin.tie(nullptr)->sync_with_stdio(false);\n    int n,m;\n   \
    \ cin >> n >> m;\n    Dinic<ll> d(n,0,n-1);\n    for(int i=0;i<m;i++){\n     \
    \   int u,v;\n        ll c;\n        cin >> u >> v >> c;\n        d.add_edge(u,v,c);\n\
    \    }\n    cout << d.flow() << \"\\n\";\n}\n"
  dependsOn:
  - src/contest/template.hpp
  - src/flows/dinic.hpp
  isVerificationFile: true
  path: verify/flows/dinic/maximum_flow.test.cpp
  requiredBy: []
  timestamp: '2026-12-09 00:06:27+07:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/flows/dinic/maximum_flow.test.cpp
layout: document
redirect_from:
- /verify/verify/flows/dinic/maximum_flow.test.cpp
- /verify/verify/flows/dinic/maximum_flow.test.cpp.html
title: verify/flows/dinic/maximum_flow.test.cpp
---
