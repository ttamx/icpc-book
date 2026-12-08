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
  bundledCode: "#line 2 \"src/string/rolling-hash.hpp\"\n\n/**\n * Author: Teetat\
    \ T.\n * Date: 2026-12-08\n * Description: Polynomial hash mod $2^{61}-1$. get(l,r)\
    \ hashes\n * $s[l,r)$. Values of $s$ must be in $[0, 2^{61}-1)$. Use a random\n\
    \ * base, the same one for strings you compare.\n * Usage: random_device rd; default_random_engine\
    \ e(rd());\n * u64 b=uniform_int_distribution<u64>(1,(1LL<<61)-2)(e);\n * RollingHash\
    \ ha(a,b),hb(t,b); ha.get(l,r)==hb.get(l2,r2)\n * Time: $O(N)$ build, $O(1)$ query.\n\
    \ */\n\nstruct RollingHash{\n\tstatic constexpr u64 M=(1ULL<<61)-1;\n\tstatic\
    \ u64 mul(u64 a,u64 b){\n\t\tauto x=(unsigned __int128)a*b;\n\t\tx=(x>>61)+(x&M);\n\
    \t\treturn x>=M?x-M:x;\n\t}\n\tvector<u64> h,p;\n\ttemplate<class S>\n\tRollingHash(const\
    \ S &s,u64 b):h(SZ(s)+1),p(SZ(s)+1,1){\n\t\tfor(int i=0;i<SZ(s);i++){\n\t\t\t\
    p[i+1]=mul(p[i],b);\n\t\t\th[i+1]=mul(h[i],b)+s[i];\n\t\t\tif(h[i+1]>=M)h[i+1]-=M;\n\
    \t\t}\n\t}\n\tu64 get(int l,int r){\n\t\tu64 x=h[r]+M-mul(h[l],p[r-l]);\n\t\t\
    return x>=M?x-M:x;\n\t}\n};\n"
  code: "#pragma once\n\n/**\n * Author: Teetat T.\n * Date: 2026-12-08\n * Description:\
    \ Polynomial hash mod $2^{61}-1$. get(l,r) hashes\n * $s[l,r)$. Values of $s$\
    \ must be in $[0, 2^{61}-1)$. Use a random\n * base, the same one for strings\
    \ you compare.\n * Usage: random_device rd; default_random_engine e(rd());\n *\
    \ u64 b=uniform_int_distribution<u64>(1,(1LL<<61)-2)(e);\n * RollingHash ha(a,b),hb(t,b);\
    \ ha.get(l,r)==hb.get(l2,r2)\n * Time: $O(N)$ build, $O(1)$ query.\n */\n\nstruct\
    \ RollingHash{\n\tstatic constexpr u64 M=(1ULL<<61)-1;\n\tstatic u64 mul(u64 a,u64\
    \ b){\n\t\tauto x=(unsigned __int128)a*b;\n\t\tx=(x>>61)+(x&M);\n\t\treturn x>=M?x-M:x;\n\
    \t}\n\tvector<u64> h,p;\n\ttemplate<class S>\n\tRollingHash(const S &s,u64 b):h(SZ(s)+1),p(SZ(s)+1,1){\n\
    \t\tfor(int i=0;i<SZ(s);i++){\n\t\t\tp[i+1]=mul(p[i],b);\n\t\t\th[i+1]=mul(h[i],b)+s[i];\n\
    \t\t\tif(h[i+1]>=M)h[i+1]-=M;\n\t\t}\n\t}\n\tu64 get(int l,int r){\n\t\tu64 x=h[r]+M-mul(h[l],p[r-l]);\n\
    \t\treturn x>=M?x-M:x;\n\t}\n};\n"
  dependsOn: []
  isVerificationFile: false
  path: src/string/rolling-hash.hpp
  requiredBy: []
  timestamp: '2026-12-09 00:06:27+07:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: src/string/rolling-hash.hpp
layout: document
redirect_from:
- /library/src/string/rolling-hash.hpp
- /library/src/string/rolling-hash.hpp.html
title: src/string/rolling-hash.hpp
---
