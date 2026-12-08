---
data:
  _extendedDependsOn: []
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/flows/weighted-perfect-matching/assignment.test.cpp
    title: verify/flows/weighted-perfect-matching/assignment.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 2 \"src/flows/weighted-perfect-matching.hpp\"\n\n/**\n * Author:\
    \ Teetat T.\n * Date: 2026-10-26\n * Description: Min-cost assignment: given an\
    \ n x m cost matrix\n * (n<=m), match every row to a distinct column. Returns\n\
    \ * {cost, match} with match[i] = column of row i. Negate for max.\n * Time: O(N^2\
    \ M).\n */\n\ntemplate<class T>\npair<T,vector<int>> weighted_perfect_matching(\n\
    \    const vector<vector<T>> &a){\n    int n=SZ(a),m=n?SZ(a[0]):0,c,s,r;\n   \
    \ assert(n<=m);\n    vector<T> dist(m),pot(m);\n    vector<int> match(n),rev(m,-1),col(m),pre(m);\n\
    \    T d=0,nd,cost=0;\n    while(n--){\n        for(int i=0;i<m;i++)dist[i]=a[n][i],col[i]=i,pre[i]=n;\n\
    \        for(s=0;;){\n            for(int i=s;i<m;i++){\n                c=col[i];\n\
    \                nd=dist[c]-pot[c];\n                if(i==s||d>nd)d=nd,swap(col[s],col[i]);\n\
    \            }\n            if((r=rev[c=col[s++]])==-1)break;\n            for(int\
    \ i=0;i<m;i++)\n                if(dist[i]>(nd=a[r][i]-a[r][c]+dist[c]))\n   \
    \                 dist[i]=nd,pre[i]=r;\n        }\n        cost+=dist[c];\n  \
    \      while(s--)pot[col[s]]=dist[col[s]]-d;\n        for(;r!=n;swap(c,match[r]))r=rev[c]=pre[c];\n\
    \    }\n    return {cost,match};\n}\n"
  code: "#pragma once\n\n/**\n * Author: Teetat T.\n * Date: 2026-10-26\n * Description:\
    \ Min-cost assignment: given an n x m cost matrix\n * (n<=m), match every row\
    \ to a distinct column. Returns\n * {cost, match} with match[i] = column of row\
    \ i. Negate for max.\n * Time: O(N^2 M).\n */\n\ntemplate<class T>\npair<T,vector<int>>\
    \ weighted_perfect_matching(\n    const vector<vector<T>> &a){\n    int n=SZ(a),m=n?SZ(a[0]):0,c,s,r;\n\
    \    assert(n<=m);\n    vector<T> dist(m),pot(m);\n    vector<int> match(n),rev(m,-1),col(m),pre(m);\n\
    \    T d=0,nd,cost=0;\n    while(n--){\n        for(int i=0;i<m;i++)dist[i]=a[n][i],col[i]=i,pre[i]=n;\n\
    \        for(s=0;;){\n            for(int i=s;i<m;i++){\n                c=col[i];\n\
    \                nd=dist[c]-pot[c];\n                if(i==s||d>nd)d=nd,swap(col[s],col[i]);\n\
    \            }\n            if((r=rev[c=col[s++]])==-1)break;\n            for(int\
    \ i=0;i<m;i++)\n                if(dist[i]>(nd=a[r][i]-a[r][c]+dist[c]))\n   \
    \                 dist[i]=nd,pre[i]=r;\n        }\n        cost+=dist[c];\n  \
    \      while(s--)pot[col[s]]=dist[col[s]]-d;\n        for(;r!=n;swap(c,match[r]))r=rev[c]=pre[c];\n\
    \    }\n    return {cost,match};\n}"
  dependsOn: []
  isVerificationFile: false
  path: src/flows/weighted-perfect-matching.hpp
  requiredBy: []
  timestamp: '2026-12-09 00:06:27+07:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/flows/weighted-perfect-matching/assignment.test.cpp
documentation_of: src/flows/weighted-perfect-matching.hpp
layout: document
redirect_from:
- /library/src/flows/weighted-perfect-matching.hpp
- /library/src/flows/weighted-perfect-matching.hpp.html
title: src/flows/weighted-perfect-matching.hpp
---
