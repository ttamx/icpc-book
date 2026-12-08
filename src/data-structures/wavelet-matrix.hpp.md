---
data:
  _extendedDependsOn: []
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/data-structures/wavelet-matrix/range_kth_smallest.test.cpp
    title: verify/data-structures/wavelet-matrix/range_kth_smallest.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/data-structures/wavelet-matrix/static_range_frequency.test.cpp
    title: verify/data-structures/wavelet-matrix/static_range_frequency.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 2 \"src/data-structures/wavelet-matrix.hpp\"\n\n/**\n * Author:\
    \ Teetat T.\n * Date: 2026-12-08\n * Description: Wavelet matrix, $0 \\le a_i\
    \ < 2^{lg}$. kth(l,r,k):\n * $k$-th smallest (0-indexed) in $a[l,r)$ and the sum\
    \ of the $k$\n * smallest. count(l,r,x): \\# and sum of values $< x$ in $a[l,r)$,\n\
    \ * $0 \\le x < 2^{lg}$; rectangle = count(y2)-count(y1).\n * Time: $O(N \\cdot\
    \ lg)$ build, $O(lg)$ query.\n * Status: stress-tested\n */\n\nstruct WaveletMatrix{\n\
    \tint n,lg;\n\tvector<int> nz;\n\tvector<vector<int>> z;\n\tvector<vector<ll>>\
    \ s;\n\tWaveletMatrix(vector<int> a,int lg=30):n(SZ(a)),lg(lg),\n\t\tnz(lg),z(lg,vector<int>(n+1)),s(lg,vector<ll>(n+1)){\n\
    \t\tfor(int b=lg-1;b>=0;b--){\n\t\t\tvector<int> L,R;\n\t\t\tfor(int i=0;i<n;i++){\n\
    \t\t\t\tz[b][i+1]=z[b][i]+!(a[i]>>b&1);\n\t\t\t\t(a[i]>>b&1?R:L).pb(a[i]);\n\t\
    \t\t}\n\t\t\tnz[b]=SZ(L),a=L,a.insert(a.end(),ALL(R));\n\t\t\tfor(int i=0;i<n;i++)s[b][i+1]=s[b][i]+a[i];\n\
    \t\t}\n\t}\n\tpair<int,ll> kth(int l,int r,int k){\n\t\tint res=0;ll sum=0;\n\t\
    \tfor(int b=lg-1;b>=0;b--){\n\t\t\tint zl=z[b][l],zr=z[b][r];\n\t\t\tif(k<zr-zl)l=zl,r=zr;\n\
    \t\t\telse{\n\t\t\t\tsum+=s[b][zr]-s[b][zl],k-=zr-zl,res|=1<<b;\n\t\t\t\tl+=nz[b]-zl,r+=nz[b]-zr;\n\
    \t\t\t}\n\t\t}\n\t\treturn {res,sum+(ll)res*k};\n\t}\n\tpair<int,ll> count(int\
    \ l,int r,int x){ // values < x\n\t\tint c=0;ll sum=0;\n\t\tfor(int b=lg-1;b>=0;b--){\n\
    \t\t\tint zl=z[b][l],zr=z[b][r];\n\t\t\tif(x>>b&1)c+=zr-zl,sum+=s[b][zr]-s[b][zl],\n\
    \t\t\t\tl+=nz[b]-zl,r+=nz[b]-zr;\n\t\t\telse l=zl,r=zr;\n\t\t}\n\t\treturn {c,sum};\n\
    \t}\n};\n"
  code: "#pragma once\n\n/**\n * Author: Teetat T.\n * Date: 2026-12-08\n * Description:\
    \ Wavelet matrix, $0 \\le a_i < 2^{lg}$. kth(l,r,k):\n * $k$-th smallest (0-indexed)\
    \ in $a[l,r)$ and the sum of the $k$\n * smallest. count(l,r,x): \\# and sum of\
    \ values $< x$ in $a[l,r)$,\n * $0 \\le x < 2^{lg}$; rectangle = count(y2)-count(y1).\n\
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
    \t}\n};\n"
  dependsOn: []
  isVerificationFile: false
  path: src/data-structures/wavelet-matrix.hpp
  requiredBy: []
  timestamp: '2026-12-09 00:06:27+07:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/data-structures/wavelet-matrix/range_kth_smallest.test.cpp
  - verify/data-structures/wavelet-matrix/static_range_frequency.test.cpp
documentation_of: src/data-structures/wavelet-matrix.hpp
layout: document
redirect_from:
- /library/src/data-structures/wavelet-matrix.hpp
- /library/src/data-structures/wavelet-matrix.hpp.html
title: src/data-structures/wavelet-matrix.hpp
---
