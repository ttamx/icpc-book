---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: src/contest/template.hpp
    title: src/contest/template.hpp
  - icon: ':heavy_check_mark:'
    path: src/geometry/CircleTangents.h
    title: src/geometry/CircleTangents.h
  - icon: ':heavy_check_mark:'
    path: src/geometry/Point.h
    title: src/geometry/Point.h
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    ERROR: 1e-5
    PROBLEM: https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=CGL_7_G
    links:
    - https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=CGL_7_G
  bundledCode: "Traceback (most recent call last):\n  File \"/opt/hostedtoolcache/Python/3.15.2/x64/lib/python3.15/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/opt/hostedtoolcache/Python/3.15.2/x64/lib/python3.15/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/opt/hostedtoolcache/Python/3.15.2/x64/lib/python3.15/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 401, in update\n    self.update(self._resolve(pathlib.Path(included), included_from=path))\n\
    \    ~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/opt/hostedtoolcache/Python/3.15.2/x64/lib/python3.15/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ src/geometry/CircleTangents.h: line 13: #pragma once found in a non-first line\n"
  code: "#define PROBLEM \"https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=CGL_7_G\"\
    \n#define ERROR 1e-5\n#include \"src/contest/template.hpp\"\n#include \"src/geometry/CircleTangents.h\"\
    \n\nusing P = Point<double>;\nP rd(){\n    double x,y;\n    cin >> x >> y;\n \
    \   return P(x,y);\n}\n\nint main(){\n    cin.tie(nullptr)->sync_with_stdio(false);\n\
    \    cout << fixed << setprecision(10);\n    P a=rd();\n    double r1;\n    cin\
    \ >> r1;\n    P b=rd();\n    double r2;\n    cin >> r2;\n    vector<P> v;\n  \
    \  for(double s:{1,-1})\n        for(auto [p,q]:tangents(a,r1,b,r2*s))v.pb(p);\n\
    \    sort(ALL(v),[](P x,P y){\n        return abs(x.x-y.x)>1e-9?x.x<y.x:x.y<y.y;});\n\
    \    for(P p:v)cout << p.x << \" \" << p.y << \"\\n\";\n}\n"
  dependsOn:
  - src/contest/template.hpp
  - src/geometry/CircleTangents.h
  - src/geometry/Point.h
  isVerificationFile: true
  path: verify/geometry/circle-tangents/common_tangent.test.cpp
  requiredBy: []
  timestamp: '2026-12-09 00:06:27+07:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/geometry/circle-tangents/common_tangent.test.cpp
layout: document
redirect_from:
- /verify/verify/geometry/circle-tangents/common_tangent.test.cpp
- /verify/verify/geometry/circle-tangents/common_tangent.test.cpp.html
title: verify/geometry/circle-tangents/common_tangent.test.cpp
---
