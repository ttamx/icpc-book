---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: src/contest/template.hpp
    title: src/contest/template.hpp
  - icon: ':heavy_check_mark:'
    path: src/data-structures/line-container.hpp
    title: src/data-structures/line-container.hpp
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/line_add_get_min
    links:
    - https://judge.yosupo.jp/problem/line_add_get_min
  bundledCode: "#line 1 \"verify/data-structures/line-container/line_add_get_min.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/line_add_get_min\"\n#line\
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
    mt19937_64 rng64(seed);\n#line 2 \"src/data-structures/line-container.hpp\"\n\n\
    /**\n * Author: Teetat T.\n * Description: Line Container (Minimize).\n * Time:\
    \ O(\\log N)\n */\n\nstruct Line{\n    ll m,c;\n    mutable ll p;\n    bool operator<(const\
    \ Line &o)const{return m>o.m;}\n    bool operator<(ll x)const{return p<x;}\n};\n\
    \nstruct LineContainer:multiset<Line,less<>>{\n    ll div(ll a,ll b){\n      \
    \  return a/b-((a^b)<0&&a%b);\n    }\n    bool isect(iterator x,iterator y){\n\
    \        if(y==end())return x->p=LINF,false;\n        if(x->m==y->m)x->p=x->c<=y->c?LINF:-LINF;\n\
    \        else x->p=div(x->c-y->c,y->m-x->m);\n        return x->p>=y->p;\n   \
    \ }\n    void add(ll m,ll c){\n        auto x=insert({m,c,0}),y=next(x);\n   \
    \     while(isect(x,y))y=erase(y);\n        if((y=x)!=begin()&&isect(--x,y))isect(x,erase(y));\n\
    \        while((y=x)!=begin()&&(--x)->p>=y->p)isect(x,erase(y));\n    }\n    ll\
    \ get(ll x){\n        if(empty())return LINF;\n        auto l=lower_bound(x);\n\
    \        return l->m*x+l->c;\n    }\n};\n#line 4 \"verify/data-structures/line-container/line_add_get_min.test.cpp\"\
    \n\nint n,q;\nLineContainer cht;\n\nint main(){\n    cin.tie(nullptr)->sync_with_stdio(false);\n\
    \    cin >> n >> q;\n    for(int i=0;i<n;i++){\n        ll a,b;\n        cin >>\
    \ a >> b;\n        cht.add(a,b);\n    }\n    while(q--){\n        int op;\n  \
    \      cin >> op;\n        if(op==0){\n            ll a,b;\n            cin >>\
    \ a >> b;\n            cht.add(a,b);\n        }else{\n            ll p;\n    \
    \        cin >> p;\n            cout << cht.get(p) << \"\\n\";\n        }\n  \
    \  }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/line_add_get_min\"\n#include\
    \ \"src/contest/template.hpp\"\n#include \"src/data-structures/line-container.hpp\"\
    \n\nint n,q;\nLineContainer cht;\n\nint main(){\n    cin.tie(nullptr)->sync_with_stdio(false);\n\
    \    cin >> n >> q;\n    for(int i=0;i<n;i++){\n        ll a,b;\n        cin >>\
    \ a >> b;\n        cht.add(a,b);\n    }\n    while(q--){\n        int op;\n  \
    \      cin >> op;\n        if(op==0){\n            ll a,b;\n            cin >>\
    \ a >> b;\n            cht.add(a,b);\n        }else{\n            ll p;\n    \
    \        cin >> p;\n            cout << cht.get(p) << \"\\n\";\n        }\n  \
    \  }\n}"
  dependsOn:
  - src/contest/template.hpp
  - src/data-structures/line-container.hpp
  isVerificationFile: true
  path: verify/data-structures/line-container/line_add_get_min.test.cpp
  requiredBy: []
  timestamp: '2026-12-09 00:06:27+07:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/data-structures/line-container/line_add_get_min.test.cpp
layout: document
redirect_from:
- /verify/verify/data-structures/line-container/line_add_get_min.test.cpp
- /verify/verify/data-structures/line-container/line_add_get_min.test.cpp.html
title: verify/data-structures/line-container/line_add_get_min.test.cpp
---
