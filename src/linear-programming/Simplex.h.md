---
data:
  _extendedDependsOn: []
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: h
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "Traceback (most recent call last):\n  File \"/opt/hostedtoolcache/Python/3.15.2/x64/lib/python3.15/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/opt/hostedtoolcache/Python/3.15.2/x64/lib/python3.15/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/opt/hostedtoolcache/Python/3.15.2/x64/lib/python3.15/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ src/linear-programming/Simplex.h: line 14: #pragma once found in a non-first\
    \ line\n"
  code: "/**\n * Author: Stanford\n * Source: Stanford Notebook\n * License: MIT\n\
    \ * Description: Max $c^T x$ s.t.\\ $Ax \\le b$, $x \\ge 0$. Returns\n * -inf\
    \ if infeasible, inf if unbounded; $x$ = an optimum.\n * Usage:\n * vvd A = {{1,-1},\
    \ {-1,1}, {-1,-2}};\n * vd b = {1,1,-4}, c = {-1,-1}, x;\n * T val = LPSolver(A,\
    \ b, c).solve(x);\n * Time: O(NM * \\#pivots), $O(2^n)$ worst case.\n * Status:\
    \ seems to work?\n */\n#pragma once\n\nusing T = double; // long double, Rational,\
    \ double + mod<P>...\nusing vd = vector<T>;\nusing vvd = vector<vd>;\nconst T\
    \ eps=1e-8,inf=1/.0;\n#define ltj(X) if(s==-1||pair(X[j],N[j])<pair(X[s],N[s]))s=j\n\
    \nstruct LPSolver{\n\tint m,n;vector<int> N,B;vvd D;\n\tLPSolver(const vvd &A,const\
    \ vd &b,const vd &c)\n\t\t:m(SZ(b)),n(SZ(c)),N(n+1),B(m),D(m+2,vd(n+2)){\n\t\t\
    for(int i=0;i<m;i++)copy(ALL(A[i]),D[i].begin()),\n\t\t\tB[i]=n+i,D[i][n]=-1,D[i][n+1]=b[i];\n\
    \t\tfor(int j=0;j<n;j++)N[j]=j,D[m][j]=-c[j];\n\t\tN[n]=-1,D[m+1][n]=1;\n\t}\n\
    \tvoid pivot(int r,int s){\n\t\tT *a=D[r].data(),inv=1/a[s];\n\t\tfor(int i=0;i<m+2;i++)if(i!=r&&abs(D[i][s])>eps){\n\
    \t\t\tT *b=D[i].data(),inv2=b[s]*inv;\n\t\t\tfor(int j=0;j<n+2;j++)b[j]-=a[j]*inv2;\n\
    \t\t\tb[s]=a[s]*inv2;\n\t\t}\n\t\tfor(int j=0;j<n+2;j++)if(j!=s)D[r][j]*=inv;\n\
    \t\tfor(int i=0;i<m+2;i++)if(i!=r)D[i][s]*=-inv;\n\t\tD[r][s]=inv,swap(B[r],N[s]);\n\
    \t}\n\tbool simplex(int phase){\n\t\tfor(int x=m+phase-1;;){\n\t\t\tint s=-1,r=-1;\n\
    \t\t\tfor(int j=0;j<=n;j++)if(N[j]!=-phase)ltj(D[x]);\n\t\t\tif(D[x][s]>=-eps)return\
    \ true;\n\t\t\tauto q=[&](int i){\n\t\t\t\treturn pair(D[i][n+1]/D[i][s],B[i]);};\n\
    \t\t\tfor(int i=0;i<m;i++)\n\t\t\t\tif(D[i][s]>eps&&(r==-1||q(i)<q(r)))r=i;\n\t\
    \t\tif(r==-1)return false;\n\t\t\tpivot(r,s);\n\t\t}\n\t}\n\tT solve(vd &x){\n\
    \t\tint r=0;\n\t\tfor(int i=1;i<m;i++)if(D[i][n+1]<D[r][n+1])r=i;\n\t\tif(D[r][n+1]<-eps){\n\
    \t\t\tpivot(r,n);\n\t\t\tif(!simplex(2)||D[m+1][n+1]<-eps)return -inf;\n\t\t\t\
    for(int i=0;i<m;i++)if(B[i]==-1){\n\t\t\t\tint s=0;\n\t\t\t\tfor(int j=1;j<=n;j++)ltj(D[i]);\n\
    \t\t\t\tpivot(i,s);\n\t\t\t}\n\t\t}\n\t\tbool ok=simplex(1);x=vd(n);\n\t\tfor(int\
    \ i=0;i<m;i++)if(B[i]<n)x[B[i]]=D[i][n+1];\n\t\treturn ok?D[m][n+1]:inf;\n\t}\n\
    };\n"
  dependsOn: []
  isVerificationFile: false
  path: src/linear-programming/Simplex.h
  requiredBy: []
  timestamp: '2026-12-09 00:06:27+07:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: src/linear-programming/Simplex.h
layout: document
redirect_from:
- /library/src/linear-programming/Simplex.h
- /library/src/linear-programming/Simplex.h.html
title: src/linear-programming/Simplex.h
---
