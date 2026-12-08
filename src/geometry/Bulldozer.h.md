---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: src/geometry/Point.h
    title: src/geometry/Point.h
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
    \ src/geometry/Bulldozer.h: line 13: #pragma once found in a non-first line\n"
  code: "/**\n * Author: Teetat T.\n * Date: 2026-12-08\n * License: CC0\n * Description:\
    \ Rotating sweep line. Sorts $a$, visits pairs $i>j$ in\n * ccw order of $d=a_i-a_j$;\
    \ then $|pos_i-pos_j|=1$, earlier ord is\n * right of $a_j \\to a_i$, later is\
    \ left. f runs before the swap.\n * Distinct points; collinear OK.\n * Usage:\
    \ bulldozer(a,f) with f(int i,int j,vi ord,vi pos) by ref.\n * Time: O(n^2 \\\
    log n)\n * Status: stress-tested\n */\n#pragma once\n#include \"src/geometry/Point.h\"\
    \n\nusing P = Point<ll>;\n\ntemplate<class F>\nvoid bulldozer(vector<P> &a,F f){\n\
    \tint n=SZ(a);\n\tsort(ALL(a));\n\tvector<int> ord(n),pos(n);\n\tiota(ALL(ord),0),iota(ALL(pos),0);\n\
    \tvector<pair<int,int>> v;\n\tfor(int i=0;i<n;i++)for(int j=0;j<i;j++)v.eb(i,j);\n\
    \tauto d=[&](auto x){return a[x.first]-a[x.second];};\n\tsort(ALL(v),[&](auto\
    \ x,auto y){\n\t\tll c=d(x).cross(d(y));\n\t\treturn c?c>0:x<y;\n\t});\n\tfor(auto\
    \ [i,j]:v){\n\t\tf(i,j,ord,pos);\n\t\tswap(ord[pos[i]],ord[pos[j]]),swap(pos[i],pos[j]);\n\
    \t}\n}\n"
  dependsOn:
  - src/geometry/Point.h
  isVerificationFile: false
  path: src/geometry/Bulldozer.h
  requiredBy: []
  timestamp: '2026-12-09 00:06:27+07:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: src/geometry/Bulldozer.h
layout: document
redirect_from:
- /library/src/geometry/Bulldozer.h
- /library/src/geometry/Bulldozer.h.html
title: src/geometry/Bulldozer.h
---
