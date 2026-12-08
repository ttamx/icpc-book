---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: src/contest/template.hpp
    title: src/contest/template.hpp
  - icon: ':heavy_check_mark:'
    path: src/convolution/max-plus-convolution.hpp
    title: src/convolution/max-plus-convolution.hpp
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/min_plus_convolution_convex_arbitrary
    links:
    - https://judge.yosupo.jp/problem/min_plus_convolution_convex_arbitrary
  bundledCode: "#line 1 \"verify/convolution/max-plus-convolution/min_plus_convolution_convex_arbitrary.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/min_plus_convolution_convex_arbitrary\"\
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
    mt19937_64 rng64(seed);\n#line 2 \"src/convolution/max-plus-convolution.hpp\"\n\
    \n/**\n * Author: Teetat T.\n * Date: 2024-09-01\n * Description: Max Plus Convolution.\
    \ Find $C[k]=\\max_{i+j=k}\\{A[i]+B[j]\\}$\n * for arbitrary $A$ and concave $B$\
    \ ($B[i]-B[i-1]\\ge B[i+1]-B[i]$).\n * smawck is the SMAWK algorithm for row-wise\
    \ maxima of a totally\n * monotone matrix; f(i,j,k) is true if $M[i][j]\\le M[i][k]$\n\
    \ * (i.e. column k is at least as good as j, higher is better).\n * Time: $O(N+M)$.\n\
    \ */\n\ntemplate<class F>\nvector<int> smawck(const F &f,const vector<int> &rows,\n\
    \                   const vector<int> &cols){\n    int n=SZ(rows),m=SZ(cols);\n\
    \    if(max(n,m)<=2){\n        vector<int> ans(n,-1);\n        for(int i=0;i<n;i++)for(int\
    \ j:cols)\n            if(ans[i]==-1||f(rows[i],ans[i],j))ans[i]=j;\n        return\
    \ ans;\n    }\n    if(n<m){\n        vector<int> st;\n        for(int j:cols){\n\
    \            while(SZ(st)&&f(rows[SZ(st)-1],st.back(),j))\n                st.pop_back();\n\
    \            if(SZ(st)<n)st.emplace_back(j);\n        }\n        return smawck(f,rows,st);\n\
    \    }\n    vector<int> ans(n,-1),nr;\n    for(int i=1;i<n;i+=2)nr.emplace_back(rows[i]);\n\
    \    auto res=smawck(f,nr,cols);\n    for(int i=0;i<SZ(nr);i++)ans[2*i+1]=res[i];\n\
    \    for(int i=0,l=0,r=0;i<n;i+=2){\n        if(i+1==n)r=m;\n        while(r<m&&cols[r]<=ans[i+1])r++;\n\
    \        for(ans[i]=cols[l];l+1<r;)\n            if(f(rows[i],ans[i],cols[++l]))ans[i]=cols[l];\n\
    \    }\n    return ans;\n}\ntemplate<class F>\nvector<int> smawck(const F &f,int\
    \ n,int m){\n    vector<int> r(n),c(m);iota(ALL(r),0);iota(ALL(c),0);\n    return\
    \ smawck(f,r,c);\n}\ntemplate<class T>\nvector<T> max_plus_convolution_arbitary_convex(vector<T>\
    \ a,\n        const vector<T> &b){\n    int n=SZ(a),m=SZ(b);if(!n||!m)return {};\n\
    \    if(m==1){for(auto &x:a)x+=b[0];return a;}\n    auto f=[&](int i,int j){return\
    \ a[j]+b[i-j];};\n    auto cmp=[&](int i,int j,int k){\n        return i>=k&&(i-j>=m||f(i,j)<=f(i,k));};\n\
    \    auto best=smawck(cmp,n+m-1,n);vector<T> ans(n+m-1);\n    for(int i=0;i<n+m-1;i++)ans[i]=f(i,best[i]);\n\
    \    return ans;\n}\n#line 4 \"verify/convolution/max-plus-convolution/min_plus_convolution_convex_arbitrary.test.cpp\"\
    \n\nint main(){\n    cin.tie(nullptr)->sync_with_stdio(false);\n    int n,m;\n\
    \    cin >> n >> m;\n    vector<ll> a(n),b(m); // a convex -> -a concave\n   \
    \ for(auto &x:a)cin >> x,x=-x;\n    for(auto &x:b)cin >> x,x=-x;\n    auto c=max_plus_convolution_arbitary_convex(b,a);\n\
    \    for(int i=0;i<n+m-1;i++)cout << -c[i] << \" \\n\"[i==n+m-2];\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/min_plus_convolution_convex_arbitrary\"\
    \n#include \"src/contest/template.hpp\"\n#include \"src/convolution/max-plus-convolution.hpp\"\
    \n\nint main(){\n    cin.tie(nullptr)->sync_with_stdio(false);\n    int n,m;\n\
    \    cin >> n >> m;\n    vector<ll> a(n),b(m); // a convex -> -a concave\n   \
    \ for(auto &x:a)cin >> x,x=-x;\n    for(auto &x:b)cin >> x,x=-x;\n    auto c=max_plus_convolution_arbitary_convex(b,a);\n\
    \    for(int i=0;i<n+m-1;i++)cout << -c[i] << \" \\n\"[i==n+m-2];\n}\n"
  dependsOn:
  - src/contest/template.hpp
  - src/convolution/max-plus-convolution.hpp
  isVerificationFile: true
  path: verify/convolution/max-plus-convolution/min_plus_convolution_convex_arbitrary.test.cpp
  requiredBy: []
  timestamp: '2026-12-09 00:06:27+07:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/convolution/max-plus-convolution/min_plus_convolution_convex_arbitrary.test.cpp
layout: document
redirect_from:
- /verify/verify/convolution/max-plus-convolution/min_plus_convolution_convex_arbitrary.test.cpp
- /verify/verify/convolution/max-plus-convolution/min_plus_convolution_convex_arbitrary.test.cpp.html
title: verify/convolution/max-plus-convolution/min_plus_convolution_convex_arbitrary.test.cpp
---
