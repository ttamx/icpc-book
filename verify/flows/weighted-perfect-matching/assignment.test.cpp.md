---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: src/contest/template.hpp
    title: src/contest/template.hpp
  - icon: ':heavy_check_mark:'
    path: src/flows/weighted-perfect-matching.hpp
    title: src/flows/weighted-perfect-matching.hpp
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/assignment
    links:
    - https://judge.yosupo.jp/problem/assignment
  bundledCode: "#line 1 \"verify/flows/weighted-perfect-matching/assignment.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/assignment\"\n#line 2 \"src/contest/template.hpp\"\
    \n#include<bits/stdc++.h>\n#include<ext/pb_ds/assoc_container.hpp>\n#include<ext/pb_ds/tree_policy.hpp>\n\
    \ \nusing namespace std;\nusing namespace __gnu_pbds;\n\n#define pb push_back\n\
    #define eb emplace_back\n\n#define ALL(a) a.begin(),a.end()\n#define RALL(a) a.rbegin(),a.rend()\n\
    #define SORT(a) sort(ALL(a))\n#define RSORT(a) sort(RALL(a))\n#define REV(a) reverse(ALL(a))\n\
    #define UNI(a) a.erase(unique(ALL(a)),a.end())\n#define SZ(a) (int)(a.size())\n\
    #define LB(a,x) (int)(lower_bound(ALL(a),x)-a.begin())\n#define UB(a,x) (int)(upper_bound(ALL(a),x)-a.begin())\n\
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
    mt19937_64 rng64(seed);\n#line 2 \"src/flows/weighted-perfect-matching.hpp\"\n\
    \n/**\n * Author: Teetat T.\n * Date: 2026-10-26\n * Description: Min-cost assignment:\
    \ given an n x m cost matrix\n * (n<=m), match every row to a distinct column.\
    \ Returns\n * {cost, match} with match[i] = column of row i. Negate for max.\n\
    \ * Time: O(N^2 M).\n */\n\ntemplate<class T>\npair<T,vector<int>> weighted_perfect_matching(\n\
    \    const vector<vector<T>> &a){\n    int n=SZ(a),m=n?SZ(a[0]):0,c,s,r;\n   \
    \ assert(n<=m);\n    vector<T> dist(m),pot(m);\n    vector<int> match(n),rev(m,-1),col(m),pre(m);\n\
    \    T d=0,nd,cost=0;\n    while(n--){\n        for(int i=0;i<m;i++)dist[i]=a[n][i],col[i]=i,pre[i]=n;\n\
    \        for(s=0;;){\n            for(int i=s;i<m;i++){\n                c=col[i];\n\
    \                nd=dist[c]-pot[c];\n                if(i==s||d>nd)d=nd,swap(col[s],col[i]);\n\
    \            }\n            if((r=rev[c=col[s++]])==-1)break;\n            for(int\
    \ i=0;i<m;i++)\n                if(dist[i]>(nd=a[r][i]-a[r][c]+dist[c]))\n   \
    \                 dist[i]=nd,pre[i]=r;\n        }\n        cost+=dist[c];\n  \
    \      while(s--)pot[col[s]]=dist[col[s]]-d;\n        for(;r!=n;swap(c,match[r]))r=rev[c]=pre[c];\n\
    \    }\n    return {cost,match};\n}\n#line 4 \"verify/flows/weighted-perfect-matching/assignment.test.cpp\"\
    \n\nint main(){\n    cin.tie(nullptr)->sync_with_stdio(false);\n    int n;\n \
    \   cin >> n;\n    vector<vector<ll>> a(n,vector<ll>(n));\n    for(auto &r:a)for(auto\
    \ &x:r)cin >> x;\n    auto [cost,match]=weighted_perfect_matching(a);\n    cout\
    \ << cost << \"\\n\";\n    for(int i=0;i<n;i++)cout << match[i] << \" \\n\"[i+1==n];\n\
    }\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/assignment\"\n#include\
    \ \"src/contest/template.hpp\"\n#include \"src/flows/weighted-perfect-matching.hpp\"\
    \n\nint main(){\n    cin.tie(nullptr)->sync_with_stdio(false);\n    int n;\n \
    \   cin >> n;\n    vector<vector<ll>> a(n,vector<ll>(n));\n    for(auto &r:a)for(auto\
    \ &x:r)cin >> x;\n    auto [cost,match]=weighted_perfect_matching(a);\n    cout\
    \ << cost << \"\\n\";\n    for(int i=0;i<n;i++)cout << match[i] << \" \\n\"[i+1==n];\n\
    }\n"
  dependsOn:
  - src/contest/template.hpp
  - src/flows/weighted-perfect-matching.hpp
  isVerificationFile: true
  path: verify/flows/weighted-perfect-matching/assignment.test.cpp
  requiredBy: []
  timestamp: '2026-12-09 00:06:27+07:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/flows/weighted-perfect-matching/assignment.test.cpp
layout: document
redirect_from:
- /verify/verify/flows/weighted-perfect-matching/assignment.test.cpp
- /verify/verify/flows/weighted-perfect-matching/assignment.test.cpp.html
title: verify/flows/weighted-perfect-matching/assignment.test.cpp
---
