---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: src/contest/template.hpp
    title: src/contest/template.hpp
  - icon: ':heavy_check_mark:'
    path: src/miscellaneous/range-inversion.hpp
    title: src/miscellaneous/range-inversion.hpp
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/static_range_inversions_query
    links:
    - https://judge.yosupo.jp/problem/static_range_inversions_query
  bundledCode: "#line 1 \"verify/miscellaneous/range-inversion/static_range_inversions_query.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/static_range_inversions_query\"\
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
    mt19937_64 rng64(seed);\n#line 2 \"src/miscellaneous/range-inversion.hpp\"\n\n\
    /**\n * Author: Teetat T.\n * Date: 2026-12-08\n * Description: Online range inversion\
    \ count, query(l,r) over\n * $a[l,r)$, any values. $\\sqrt n$ blocks: in-block\
    \ pre/suf,\n * cnt[t][j] = prefix pairs (position, block $t$), dp over blocks.\n\
    \ * Time: build $O(N\\sqrt N)$ (and memory), query $O(\\sqrt N)$\n * Status: stress-tested\n\
    \ */\n\nstruct RangeInversion{\n\tint n,B,k;\n\tvector<int> p,o; // o: positions\
    \ of each block sorted by p\n\tvector<ll> pre,suf;\n\tvector<vector<int>> cnt;\n\
    \tvector<vector<ll>> dp;\n\tRangeInversion(const vector<int> &a):n(SZ(a)),\n\t\
    \tB(max(1,(int)sqrt(n))),k((n+B-1)/B),p(n),o(n),pre(n),\n\t\tsuf(n),cnt(k,vector<int>(n+1)),dp(k+1,vector<ll>(k+1)){\n\
    \t\tiota(ALL(o),0);\n\t\tsort(ALL(o),[&](int i,int j){\n\t\t\treturn pair(a[i],i)<pair(a[j],j);});\n\
    \t\tfor(int i=0;i<n;i++)p[o[i]]=i;\n\t\tiota(ALL(o),0);\n\t\tfor(int t=0;t<k;t++){\n\
    \t\t\tint L=t*B,R=min(n,L+B);\n\t\t\tll s=0;\n\t\t\tfor(int j=L;j<R;j++){\n\t\t\
    \t\tfor(int i=L;i<j;i++)s+=p[i]>p[j];\n\t\t\t\tpre[j]=s;\n\t\t\t}\n\t\t\ts=0;\n\
    \t\t\tfor(int j=R-1;j>=L;j--){\n\t\t\t\tfor(int i=j+1;i<R;i++)s+=p[j]>p[i];\n\t\
    \t\t\tsuf[j]=s;\n\t\t\t}\n\t\t\tsort(o.begin()+L,o.begin()+R,[&](int i,int j){\n\
    \t\t\t\treturn p[i]<p[j];});\n\t\t\tvector<int> c(n+1); // c[v] = #block values\
    \ < v\n\t\t\tfor(int j=L;j<R;j++)c[p[j]+1]=1;\n\t\t\tpartial_sum(ALL(c),c.begin());\n\
    \t\t\tfor(int j=0;j<n;j++)cnt[t][j+1]=cnt[t][j]+\n\t\t\t\t(j<L?c[p[j]]:j>=R?R-L-c[p[j]+1]:0);\n\
    \t\t}\n\t\tfor(int i=k-1;i>=0;i--){\n\t\t\tint L=i*B,R=min(n,L+B);\n\t\t\tdp[i][i]=pre[R-1];\n\
    \t\t\tfor(int j=i+1;j<k;j++)\n\t\t\t\tdp[i][j]=dp[i+1][j]+dp[i][j-1]-dp[i+1][j-1]\n\
    \t\t\t\t\t+cnt[j][R]-cnt[j][L];\n\t\t}\n\t}\n\tll merge(vector<int> &x,vector<int>\
    \ &y){ // #(x>y)\n\t\tll res=0;\n\t\tfor(int i=0,j=0;i<SZ(x);res+=j,i++)\n\t\t\
    \twhile(j<SZ(y)&&y[j]<x[i])j++;\n\t\treturn res;\n\t}\n\tll query(int l,int r){\n\
    \t\tif(l>=r)return 0;\n\t\tint bl=l/B,br=(r-1)/B,L=bl*B,R=min(n,L+B),M=br*B;\n\
    \t\tvector<int> x,y;\n\t\tif(bl==br){\n\t\t\tfor(int i=L;i<R;i++){\n\t\t\t\tint\
    \ j=o[i];\n\t\t\t\tif(j<l)x.pb(p[j]);\n\t\t\t\telse if(j<r)y.pb(p[j]);\n\t\t\t\
    }\n\t\t\treturn pre[r-1]-(l>L?pre[l-1]:0)-merge(x,y);\n\t\t}\n\t\tll res=suf[l]+pre[r-1]+dp[bl+1][br-1];\n\
    \t\tfor(int t=bl+1;t<br;t++)\n\t\t\tres+=cnt[t][R]-cnt[t][l]+cnt[t][r]-cnt[t][M];\n\
    \t\tfor(int i=L;i<R;i++)if(o[i]>=l)x.pb(p[o[i]]);\n\t\tfor(int i=M;i<min(n,M+B);i++)if(o[i]<r)y.pb(p[o[i]]);\n\
    \t\treturn res+merge(x,y);\n\t}\n};\n#line 4 \"verify/miscellaneous/range-inversion/static_range_inversions_query.test.cpp\"\
    \n\nint main(){\n    cin.tie(nullptr)->sync_with_stdio(false);\n    int n,q;\n\
    \    cin >> n >> q;\n    vector<int> a(n);\n    for(auto &x:a)cin >> x;\n    RangeInversion\
    \ ri(a);\n    while(q--){\n        int l,r;\n        cin >> l >> r;\n        cout\
    \ << ri.query(l,r) << \"\\n\";\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/static_range_inversions_query\"\
    \n#include \"src/contest/template.hpp\"\n#include \"src/miscellaneous/range-inversion.hpp\"\
    \n\nint main(){\n    cin.tie(nullptr)->sync_with_stdio(false);\n    int n,q;\n\
    \    cin >> n >> q;\n    vector<int> a(n);\n    for(auto &x:a)cin >> x;\n    RangeInversion\
    \ ri(a);\n    while(q--){\n        int l,r;\n        cin >> l >> r;\n        cout\
    \ << ri.query(l,r) << \"\\n\";\n    }\n}\n"
  dependsOn:
  - src/contest/template.hpp
  - src/miscellaneous/range-inversion.hpp
  isVerificationFile: true
  path: verify/miscellaneous/range-inversion/static_range_inversions_query.test.cpp
  requiredBy: []
  timestamp: '2026-12-09 00:06:27+07:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/miscellaneous/range-inversion/static_range_inversions_query.test.cpp
layout: document
redirect_from:
- /verify/verify/miscellaneous/range-inversion/static_range_inversions_query.test.cpp
- /verify/verify/miscellaneous/range-inversion/static_range_inversions_query.test.cpp.html
title: verify/miscellaneous/range-inversion/static_range_inversions_query.test.cpp
---
