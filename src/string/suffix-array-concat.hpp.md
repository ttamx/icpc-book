---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: src/string/suffix-array.hpp
    title: src/string/suffix-array.hpp
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"src/string/suffix-array.hpp\"\n\n/**\n * Author: Teetat\
    \ T.\n * Date: 2024-06-14\n * Description: Suffix Array.\n */\n\ntemplate<class\
    \ STR>\nstruct SuffixArray{\n    int n;\n    vector<int> sa,isa,lcp;\n    // SparseTable<MinMonoid<int>>\
    \ st;\n    SuffixArray(){}\n    SuffixArray(const STR &s){init(s);}\n    void\
    \ init(const STR &s){\n        n=(int)s.size();\n        sa=isa=lcp=vector<int>(n+1);\n\
    \        sa[0]=n;\n        iota(sa.begin()+1,sa.end(),0);\n        sort(sa.begin()+1,sa.end(),\n\
    \            [&](int i,int j){return s[i]<s[j];});\n        for(int i=1;i<=n;i++){\n\
    \            int x=sa[i-1],y=sa[i];\n            isa[y]=i>1&&s[x]==s[y]?isa[x]:i;\n\
    \        }\n        for(int len=1;len<=n;len<<=1){\n            vector<int> ps(sa),pi(isa),pos(n+1);\n\
    \            iota(pos.begin(),pos.end(),0);\n            for(auto i:ps)if((i-=len)>=0)sa[pos[isa[i]]++]=i;\n\
    \            for(int i=1;i<=n;i++){\n                int x=sa[i-1],y=sa[i];\n\
    \                isa[y]=pi[x]==pi[y]&&pi[x+len]==pi[y+len]\n                 \
    \   ?isa[x]:i;\n            }\n        }\n        for(int i=0,k=0;i<n;i++){\n\
    \            for(int j=sa[isa[i]-1];j+k<n&&s[j+k]==s[i+k];k++);\n            lcp[isa[i]]=k;\n\
    \            if(k)k--;\n        }\n        // st.init(lcp);\n    }\n    // int\
    \ get_lcp(int i,int j){\n    //     if(i==j)return n-i;\n    //     auto [l,r]=minmax(isa[i],isa[j]);\n\
    \    //     return st.query(l+1,r);\n    // }\n};\n\n#line 3 \"src/string/suffix-array-concat.hpp\"\
    \n\n/**\n * Author: Teetat T.\n * Date: 2026-12-08\n * Description: A substring\
    \ $w$ of $s$ = SA rank range $[l,r]$ of\n * suffixes starting with $w$, and $|w|$\
    \ ($-1$: absent, identity\n * \\{0,0,0\\}). concat gives $xy$ by binary search\
    \ inside $x$'s range;\n * it is associative, so a segment tree over $t$ with leaves\n\
    \ * leaf(A,s,t[i]) gives the range of any $t[l,r)$.\n * Usage: SuffixArray<string>\
    \ A(s); SR x=leaf(A,s,'a');\n * Time: $O(\\log n)$ per concat.\n */\n\nusing SR\
    \ = array<int,3>; // l,r,len\ntemplate<class S>\nSR concat(const SuffixArray<S>\
    \ &A,SR x,SR y){\n\tif(x[2]<0||y[2]<0)return {0,0,-1};\n\tif(!x[2])return y;\n\
    \tif(!y[2])return x;\n\tauto f=[&](int v){ // first rank in x with rank(rest)>=v\n\
    \t\tint lo=x[0],hi=x[1]+1;\n\t\twhile(lo<hi){\n\t\t\tint m=(lo+hi)/2;\n\t\t\t\
    A.isa[A.sa[m]+x[2]]<v?lo=m+1:hi=m;\n\t\t}\n\t\treturn lo;\n\t};\n\tint l=f(y[0]),r=f(y[1]+1)-1;\n\
    \tif(l>r)return {0,0,-1};\n\treturn {l,r,x[2]+y[2]};\n}\n// range of the 1-char\
    \ string c in s (s is what A was built on)\ntemplate<class S>\nSR leaf(const SuffixArray<S>\
    \ &A,const S &s,int c){\n\tauto f=[&](int v){\n\t\treturn int(partition_point(A.sa.begin()+1,A.sa.end(),\n\
    \t\t\t[&](int i){return s[i]<v;})-A.sa.begin());\n\t};\n\tint l=f(c),r=f(c+1)-1;\n\
    \treturn l>r?SR{0,0,-1}:SR{l,r,1};\n}\n"
  code: "#pragma once\n#include \"src/string/suffix-array.hpp\"\n\n/**\n * Author:\
    \ Teetat T.\n * Date: 2026-12-08\n * Description: A substring $w$ of $s$ = SA\
    \ rank range $[l,r]$ of\n * suffixes starting with $w$, and $|w|$ ($-1$: absent,\
    \ identity\n * \\{0,0,0\\}). concat gives $xy$ by binary search inside $x$'s range;\n\
    \ * it is associative, so a segment tree over $t$ with leaves\n * leaf(A,s,t[i])\
    \ gives the range of any $t[l,r)$.\n * Usage: SuffixArray<string> A(s); SR x=leaf(A,s,'a');\n\
    \ * Time: $O(\\log n)$ per concat.\n */\n\nusing SR = array<int,3>; // l,r,len\n\
    template<class S>\nSR concat(const SuffixArray<S> &A,SR x,SR y){\n\tif(x[2]<0||y[2]<0)return\
    \ {0,0,-1};\n\tif(!x[2])return y;\n\tif(!y[2])return x;\n\tauto f=[&](int v){\
    \ // first rank in x with rank(rest)>=v\n\t\tint lo=x[0],hi=x[1]+1;\n\t\twhile(lo<hi){\n\
    \t\t\tint m=(lo+hi)/2;\n\t\t\tA.isa[A.sa[m]+x[2]]<v?lo=m+1:hi=m;\n\t\t}\n\t\t\
    return lo;\n\t};\n\tint l=f(y[0]),r=f(y[1]+1)-1;\n\tif(l>r)return {0,0,-1};\n\t\
    return {l,r,x[2]+y[2]};\n}\n// range of the 1-char string c in s (s is what A\
    \ was built on)\ntemplate<class S>\nSR leaf(const SuffixArray<S> &A,const S &s,int\
    \ c){\n\tauto f=[&](int v){\n\t\treturn int(partition_point(A.sa.begin()+1,A.sa.end(),\n\
    \t\t\t[&](int i){return s[i]<v;})-A.sa.begin());\n\t};\n\tint l=f(c),r=f(c+1)-1;\n\
    \treturn l>r?SR{0,0,-1}:SR{l,r,1};\n}\n"
  dependsOn:
  - src/string/suffix-array.hpp
  isVerificationFile: false
  path: src/string/suffix-array-concat.hpp
  requiredBy: []
  timestamp: '2026-12-09 00:06:27+07:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: src/string/suffix-array-concat.hpp
layout: document
redirect_from:
- /library/src/string/suffix-array-concat.hpp
- /library/src/string/suffix-array-concat.hpp.html
title: src/string/suffix-array-concat.hpp
---
