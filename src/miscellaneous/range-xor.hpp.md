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
  bundledCode: "#line 2 \"src/miscellaneous/range-xor.hpp\"\n\n/**\n * Author: Teetat\
    \ T.\n * Date: 2024-11-27\n * Description: enumerate all ranges of x such that\
    \ l <= x xor p < r\n * as $O(\\log)$ aligned blocks query(a,b) meaning $x \\in\
    \ [a,b)$.\n */\n\ntemplate<class F>\nvoid enumerate_xor(ll p,ll l,ll r,const F\
    \ &query){\n    for(ll b=1;l<r;b<<=1){\n        if(l&b)query(l^p,(l^p)+b),l+=b;\n\
    \        if(r&b)r-=b,query(r^p,(r^p)+b);\n        if(p&b)p^=b;\n    }\n}\n"
  code: "#pragma once\n\n/**\n * Author: Teetat T.\n * Date: 2024-11-27\n * Description:\
    \ enumerate all ranges of x such that l <= x xor p < r\n * as $O(\\log)$ aligned\
    \ blocks query(a,b) meaning $x \\in [a,b)$.\n */\n\ntemplate<class F>\nvoid enumerate_xor(ll\
    \ p,ll l,ll r,const F &query){\n    for(ll b=1;l<r;b<<=1){\n        if(l&b)query(l^p,(l^p)+b),l+=b;\n\
    \        if(r&b)r-=b,query(r^p,(r^p)+b);\n        if(p&b)p^=b;\n    }\n}"
  dependsOn: []
  isVerificationFile: false
  path: src/miscellaneous/range-xor.hpp
  requiredBy: []
  timestamp: '2026-12-09 00:06:27+07:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: src/miscellaneous/range-xor.hpp
layout: document
redirect_from:
- /library/src/miscellaneous/range-xor.hpp
- /library/src/miscellaneous/range-xor.hpp.html
title: src/miscellaneous/range-xor.hpp
---
