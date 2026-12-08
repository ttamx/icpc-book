---
data:
  _extendedDependsOn: []
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"src/miscellaneous/kd-lis.hpp\"\n\n/**\n * Author: Teetat\
    \ T.\n * Date: 2026-12-08\n * Description: dp[i] = longest chain ending at $i$,\
    \ $j$ before $i$\n * iff $p_j < p_i$ in every coordinate. D[t] = points dominated\
    \ by the\n * $t$-th (lexicographic order); dp = 1 + max level met by D[t],\n *\
    \ binary searched (meeting level $v$ implies all lower, by\n * transitivity);\
    \ levels reuse slots D[0..t). Needs $n \\le N$.\n * Usage: auto dp=kd_lis<1<<15>(pts);\
    \ // pts[i] = coordinates\n * Time: $O((k+\\log n) n^2/64)$\n * Status: stress-tested\n\
    \ */\n\ntemplate<int N>\nvector<int> kd_lis(const vector<vector<int>> &p){\n\t\
    int n=SZ(p),k=n?SZ(p[0]):0,L=0;\n\tvector<int> o(n),q(n),res(n);\n\tiota(ALL(o),0);\n\
    \tsort(ALL(o),[&](int i,int j){return p[i]<p[j];});\n\tvector<bitset<N>> D(n);\n\
    \tfor(auto &b:D)b.set();\n\tfor(int d=0;d<k;d++){\n\t\tauto c=[&](int t){return\
    \ p[o[t]][d];};\n\t\tauto at=[&](int t){return c(q[t]);};\n\t\tiota(ALL(q),0);\n\
    \t\tsort(ALL(q),[&](int a,int b){return c(a)<c(b);});\n\t\tbitset<N> cur;\n\t\t\
    for(int i=0,j=0;i<n;i=j){\n\t\t\tfor(;j<n&&at(j)==at(i);j++)D[q[j]]&=cur;\n\t\t\
    \tfor(int t=i;t<j;t++)cur[q[t]]=1;\n\t\t}\n\t}\n\tfor(int t=0;t<n;t++){\n\t\t\
    int lo=0,hi=L; // largest m with D[t] & T[m-1] != 0\n\t\twhile(lo<hi){\n\t\t\t\
    int m=(lo+hi+1)/2;\n\t\t\t(D[t]&D[m-1]).any()?lo=m:hi=m-1;\n\t\t}\n\t\tres[o[t]]=lo+1;\n\
    \t\tif(L==lo)D[L++].reset(); // new level, free slot\n\t\tD[lo][t]=1;\n\t}\n\t\
    return res;\n}\n"
  code: "#pragma once\n\n/**\n * Author: Teetat T.\n * Date: 2026-12-08\n * Description:\
    \ dp[i] = longest chain ending at $i$, $j$ before $i$\n * iff $p_j < p_i$ in every\
    \ coordinate. D[t] = points dominated by the\n * $t$-th (lexicographic order);\
    \ dp = 1 + max level met by D[t],\n * binary searched (meeting level $v$ implies\
    \ all lower, by\n * transitivity); levels reuse slots D[0..t). Needs $n \\le N$.\n\
    \ * Usage: auto dp=kd_lis<1<<15>(pts); // pts[i] = coordinates\n * Time: $O((k+\\\
    log n) n^2/64)$\n * Status: stress-tested\n */\n\ntemplate<int N>\nvector<int>\
    \ kd_lis(const vector<vector<int>> &p){\n\tint n=SZ(p),k=n?SZ(p[0]):0,L=0;\n\t\
    vector<int> o(n),q(n),res(n);\n\tiota(ALL(o),0);\n\tsort(ALL(o),[&](int i,int\
    \ j){return p[i]<p[j];});\n\tvector<bitset<N>> D(n);\n\tfor(auto &b:D)b.set();\n\
    \tfor(int d=0;d<k;d++){\n\t\tauto c=[&](int t){return p[o[t]][d];};\n\t\tauto\
    \ at=[&](int t){return c(q[t]);};\n\t\tiota(ALL(q),0);\n\t\tsort(ALL(q),[&](int\
    \ a,int b){return c(a)<c(b);});\n\t\tbitset<N> cur;\n\t\tfor(int i=0,j=0;i<n;i=j){\n\
    \t\t\tfor(;j<n&&at(j)==at(i);j++)D[q[j]]&=cur;\n\t\t\tfor(int t=i;t<j;t++)cur[q[t]]=1;\n\
    \t\t}\n\t}\n\tfor(int t=0;t<n;t++){\n\t\tint lo=0,hi=L; // largest m with D[t]\
    \ & T[m-1] != 0\n\t\twhile(lo<hi){\n\t\t\tint m=(lo+hi+1)/2;\n\t\t\t(D[t]&D[m-1]).any()?lo=m:hi=m-1;\n\
    \t\t}\n\t\tres[o[t]]=lo+1;\n\t\tif(L==lo)D[L++].reset(); // new level, free slot\n\
    \t\tD[lo][t]=1;\n\t}\n\treturn res;\n}\n"
  dependsOn: []
  isVerificationFile: false
  path: src/miscellaneous/kd-lis.hpp
  requiredBy: []
  timestamp: '2026-12-09 00:06:27+07:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: src/miscellaneous/kd-lis.hpp
layout: document
redirect_from:
- /library/src/miscellaneous/kd-lis.hpp
- /library/src/miscellaneous/kd-lis.hpp.html
title: src/miscellaneous/kd-lis.hpp
---
