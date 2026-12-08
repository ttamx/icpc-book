---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: src/contest/template.hpp
    title: src/contest/template.hpp
  - icon: ':heavy_check_mark:'
    path: src/data-structures/wavelet-matrix.hpp
    title: src/data-structures/wavelet-matrix.hpp
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/static_range_frequency
    links:
    - https://judge.yosupo.jp/problem/static_range_frequency
  bundledCode: "#line 1 \"verify/data-structures/wavelet-matrix/static_range_frequency.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/static_range_frequency\"\n\
    #line 2 \"src/contest/template.hpp\"\n#include<bits/stdc++.h>\n#include<ext/pb_ds/assoc_container.hpp>\n\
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
    mt19937_64 rng64(seed);\n#line 2 \"src/data-structures/wavelet-matrix.hpp\"\n\n\
    /**\n * Author: Teetat T.\n * Date: 2026-12-08\n * Description: Wavelet matrix,\
    \ $0 \\le a_i < 2^{lg}$. kth(l,r,k):\n * $k$-th smallest (0-indexed) in $a[l,r)$\
    \ and the sum of the $k$\n * smallest. count(l,r,x): \\# and sum of values $<\
    \ x$ in $a[l,r)$,\n * $0 \\le x < 2^{lg}$; rectangle = count(y2)-count(y1).\n\
    \ * Time: $O(N \\cdot lg)$ build, $O(lg)$ query.\n * Status: stress-tested\n */\n\
    \nstruct WaveletMatrix{\n\tint n,lg;\n\tvector<int> nz;\n\tvector<vector<int>>\
    \ z;\n\tvector<vector<ll>> s;\n\tWaveletMatrix(vector<int> a,int lg=30):n(SZ(a)),lg(lg),\n\
    \t\tnz(lg),z(lg,vector<int>(n+1)),s(lg,vector<ll>(n+1)){\n\t\tfor(int b=lg-1;b>=0;b--){\n\
    \t\t\tvector<int> L,R;\n\t\t\tfor(int i=0;i<n;i++){\n\t\t\t\tz[b][i+1]=z[b][i]+!(a[i]>>b&1);\n\
    \t\t\t\t(a[i]>>b&1?R:L).pb(a[i]);\n\t\t\t}\n\t\t\tnz[b]=SZ(L),a=L,a.insert(a.end(),ALL(R));\n\
    \t\t\tfor(int i=0;i<n;i++)s[b][i+1]=s[b][i]+a[i];\n\t\t}\n\t}\n\tpair<int,ll>\
    \ kth(int l,int r,int k){\n\t\tint res=0;ll sum=0;\n\t\tfor(int b=lg-1;b>=0;b--){\n\
    \t\t\tint zl=z[b][l],zr=z[b][r];\n\t\t\tif(k<zr-zl)l=zl,r=zr;\n\t\t\telse{\n\t\
    \t\t\tsum+=s[b][zr]-s[b][zl],k-=zr-zl,res|=1<<b;\n\t\t\t\tl+=nz[b]-zl,r+=nz[b]-zr;\n\
    \t\t\t}\n\t\t}\n\t\treturn {res,sum+(ll)res*k};\n\t}\n\tpair<int,ll> count(int\
    \ l,int r,int x){ // values < x\n\t\tint c=0;ll sum=0;\n\t\tfor(int b=lg-1;b>=0;b--){\n\
    \t\t\tint zl=z[b][l],zr=z[b][r];\n\t\t\tif(x>>b&1)c+=zr-zl,sum+=s[b][zr]-s[b][zl],\n\
    \t\t\t\tl+=nz[b]-zl,r+=nz[b]-zr;\n\t\t\telse l=zl,r=zr;\n\t\t}\n\t\treturn {c,sum};\n\
    \t}\n};\n#line 4 \"verify/data-structures/wavelet-matrix/static_range_frequency.test.cpp\"\
    \n\nint main(){\n    cin.tie(nullptr)->sync_with_stdio(false);\n    int n,q;\n\
    \    cin >> n >> q;\n    vector<int> a(n);\n    for(auto &x:a)cin >> x;\n    WaveletMatrix\
    \ w(a);\n    while(q--){\n        int l,r,x;\n        cin >> l >> r >> x;\n  \
    \      cout << w.count(l,r,x+1).first-w.count(l,r,x).first << \"\\n\";\n    }\n\
    }\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/static_range_frequency\"\
    \n#include \"src/contest/template.hpp\"\n#include \"src/data-structures/wavelet-matrix.hpp\"\
    \n\nint main(){\n    cin.tie(nullptr)->sync_with_stdio(false);\n    int n,q;\n\
    \    cin >> n >> q;\n    vector<int> a(n);\n    for(auto &x:a)cin >> x;\n    WaveletMatrix\
    \ w(a);\n    while(q--){\n        int l,r,x;\n        cin >> l >> r >> x;\n  \
    \      cout << w.count(l,r,x+1).first-w.count(l,r,x).first << \"\\n\";\n    }\n\
    }\n"
  dependsOn:
  - src/contest/template.hpp
  - src/data-structures/wavelet-matrix.hpp
  isVerificationFile: true
  path: verify/data-structures/wavelet-matrix/static_range_frequency.test.cpp
  requiredBy: []
  timestamp: '2026-12-09 00:06:27+07:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/data-structures/wavelet-matrix/static_range_frequency.test.cpp
layout: document
redirect_from:
- /verify/verify/data-structures/wavelet-matrix/static_range_frequency.test.cpp
- /verify/verify/data-structures/wavelet-matrix/static_range_frequency.test.cpp.html
title: verify/data-structures/wavelet-matrix/static_range_frequency.test.cpp
---
