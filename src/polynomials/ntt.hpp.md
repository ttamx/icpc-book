---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: src/number-theory/binpow.hpp
    title: src/number-theory/binpow.hpp
  - icon: ':heavy_check_mark:'
    path: src/number-theory/modint.hpp
    title: src/number-theory/modint.hpp
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: src/polynomials/formal-power-series.hpp
    title: src/polynomials/formal-power-series.hpp
  - icon: ':heavy_check_mark:'
    path: src/polynomials/linear-recurrence.hpp
    title: src/polynomials/linear-recurrence.hpp
  - icon: ':heavy_check_mark:'
    path: src/polynomials/multipoint-evaluation.hpp
    title: src/polynomials/multipoint-evaluation.hpp
  - icon: ':heavy_check_mark:'
    path: src/polynomials/polynomial-interpolation.hpp
    title: src/polynomials/polynomial-interpolation.hpp
  - icon: ':heavy_check_mark:'
    path: src/polynomials/subproduct-tree.hpp
    title: src/polynomials/subproduct-tree.hpp
  - icon: ':warning:'
    path: src/polynomials/sum-of-powers.hpp
    title: src/polynomials/sum-of-powers.hpp
  - icon: ':heavy_check_mark:'
    path: src/polynomials/taylor-shift.hpp
    title: src/polynomials/taylor-shift.hpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/polynomials/formal-power-series/exp_of_formal_power_series.test.cpp
    title: verify/polynomials/formal-power-series/exp_of_formal_power_series.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/polynomials/formal-power-series/inv_of_formal_power_series.test.cpp
    title: verify/polynomials/formal-power-series/inv_of_formal_power_series.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/polynomials/formal-power-series/log_of_formal_power_series.test.cpp
    title: verify/polynomials/formal-power-series/log_of_formal_power_series.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/polynomials/formal-power-series/pow_of_formal_power_series.test.cpp
    title: verify/polynomials/formal-power-series/pow_of_formal_power_series.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/polynomials/formal-power-series/sqrt_of_formal_power_series.test.cpp
    title: verify/polynomials/formal-power-series/sqrt_of_formal_power_series.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/polynomials/linear-recurrence/kth_term_of_linearly_recurrent_sequence.test.cpp
    title: verify/polynomials/linear-recurrence/kth_term_of_linearly_recurrent_sequence.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/polynomials/multipoint-evaluation/multipoint_evaluation.test.cpp
    title: verify/polynomials/multipoint-evaluation/multipoint_evaluation.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/polynomials/ntt/convolution_mod.test.cpp
    title: verify/polynomials/ntt/convolution_mod.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/polynomials/polynomial-interpolation/polynomial_interpolation.test.cpp
    title: verify/polynomials/polynomial-interpolation/polynomial_interpolation.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/polynomials/taylor-shift/polynomial_taylor_shift.test.cpp
    title: verify/polynomials/taylor-shift/polynomial_taylor_shift.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 2 \"src/number-theory/binpow.hpp\"\n\n/**\n * Author: Teetat\
    \ T.\n * Date: 2024-01-15\n * Description: n-th power using divide and conquer\n\
    \ * Time: $O(\\log b)$\n */\n\ntemplate<class T>\nconstexpr T binpow(T a,ll b){\n\
    \    T res=1;\n    for(;b>0;b>>=1,a*=a)if(b&1)res*=a;\n    return res;\n}\n\n\
    #line 2 \"src/number-theory/modint.hpp\"\n\n/**\n * Author: Teetat T.\n * Date:\
    \ 2026-04-15\n * Description: modular arithmetic operations\n */\n\ntemplate<int\
    \ mod,int root=0>\nstruct ModInt{\n    using mint = ModInt;\n    \n\tstatic_assert(mod>0,\"\
    mod must be positive\");\n\n    int x;\n\n    constexpr ModInt():x(0){}\n    constexpr\
    \ ModInt(ll x):x((x%=mod)<0?x+mod:x){}\n    constexpr explicit operator int()const{return\
    \ x;}\n    constexpr int val()const{return x;}\n    constexpr static int get_mod(){return\
    \ mod;}\n    constexpr static mint get_root(){return mint(root);}\n    \n    constexpr\
    \ mint operator-()const{\n        mint res;\n        res.x=x?mod-x:0;\n      \
    \  return res;\n    }\n    constexpr mint operator+()const{return *this;}\n\n\
    \    constexpr mint inv()const{\n        int a=x,b=mod,u=1,v=0,q=0;\n        while(b>0){\n\
    \            q=a/b;\n            swap(a-=q*b,b);\n            swap(u-=q*v,v);\n\
    \        }\n        return mint(u);\n    }\n    constexpr mint pow(ll n)const{\n\
    \        mint res=1,a=*this;\n        for(;n>0;a*=a,n>>=1)if(n&1)res*=a;\n   \
    \     return res;\n    }\n    constexpr mint &operator+=(const mint &o){\n   \
    \     if((x+=o.x)>=mod)x-=mod;\n        return *this;\n    }\n    constexpr mint\
    \ &operator-=(const mint &o){\n        if((x-=o.x)<0)x+=mod;\n        return *this;\n\
    \    }\n    constexpr mint &operator*=(const mint &o){\n        x=(ll(x)*o.x)%mod;\n\
    \        return *this;\n    }\n    constexpr mint &operator/=(const mint &o){\n\
    \        return *this*=o.inv();\n    }\n\n    constexpr mint operator+(const mint\
    \ &o)const{return mint(*this)+=o;}\n    constexpr mint operator-(const mint &o)const{return\
    \ mint(*this)-=o;}\n    constexpr mint operator*(const mint &o)const{return mint(*this)*=o;}\n\
    \    constexpr mint operator/(const mint &o)const{return mint(*this)/=o;}\n\n\
    \    constexpr mint &operator++(){return *this+=mint(1);}\n    constexpr mint\
    \ &operator--(){return *this-=mint(1);}\n    constexpr mint operator++(int){mint\
    \ res=*this;*this+=mint(1);return res;}\n    constexpr mint operator--(int){mint\
    \ res=*this;*this-=mint(1);return res;}\n    \n    constexpr bool operator==(const\
    \ mint &o)const{return x==o.x;}\n    constexpr bool operator!=(const mint &o)const{return\
    \ x!=o.x;}\n    constexpr bool operator<(const mint &o)const{return x<o.x;}\n\
    \    \n    friend istream &operator>>(istream &is,mint &o){ll x{};is>>x;o=mint(x);return\
    \ is;}\n    friend ostream &operator<<(ostream &os,const mint &o){return os<<o.x;}\n\
    };\nusing mint998 = ModInt<998244353,3>;\nusing mint107 = ModInt<1000000007>;\n\
    #line 4 \"src/polynomials/ntt.hpp\"\n\n/**\n * Author: Teetat T.\n * Description:\
    \ NTT. ntt: DIF, natural in, bit-reversed out. intt:\n * DIT, bit-reversed in,\
    \ natural out, $/n$. In bit-reversed order\n * $x \\to -x$ is i\\^{}1 and the\
    \ first half is the half-size ntt.\n * Time: $O(N \\log N)$\n */\n\n// For p <\
    \ 2^30 there is also e.g. 5 << 25, 7 << 26, 479 << 21\n// and 483 << 21 (same\
    \ root = 62). The last two are > 10^9.\n\ntemplate<class mint>\nstruct NTT{\n\t\
    using vm = vector<mint>;\n\tstatic constexpr mint g=mint::get_root();\n\tstatic_assert(g!=0);\n\
    \tstatic inline vm rt{0,1}; // rt[k+j] = w_{2k}^j\n\tstatic void prep(int n){\n\
    \t\tfor(int k=SZ(rt);k<n;k*=2){\n\t\t\trt.resize(2*k);\n\t\t\tmint z[]={1,binpow(g,(mint::get_mod()-1)/(2*k))};\n\
    \t\t\tfor(int i=k;i<2*k;i++)rt[i]=rt[i/2]*z[i&1];\n\t\t}\n\t}\n\tstatic void ntt(vm\
    \ &a){\n\t\tint n=SZ(a);prep(n);\n\t\tfor(int k=n/2;k;k/=2)for(int i=0;i<n;i+=2*k)\n\
    \t\t\tfor(int j=0;j<k;j++){\n\t\t\t\tmint &x=a[i+j],&y=a[i+j+k],z=x-y;\n\t\t\t\
    \tx+=y,y=z*rt[j+k];\n\t\t\t}\n\t}\n\t// intt: copy ntt, flip the k loop to k=1;k<n;k*=2\
    \ and\n\t// use the butterfly z=y*rt[j+k],y=x-z,x+=z; then the\n\t// reverse +\
    \ scale lines below.\n\tstatic void intt(vm &a){\n\t\tint n=SZ(a);prep(n);\n\t\
    \tfor(int k=1;k<n;k*=2)for(int i=0;i<n;i+=2*k)\n\t\t\tfor(int j=0;j<k;j++){\n\t\
    \t\t\tmint &x=a[i+j],&y=a[i+j+k],z=y*rt[j+k];\n\t\t\t\ty=x-z,x+=z;\n\t\t\t}\n\t\
    \treverse(a.begin()+1,a.end());\n\t\tmint iv=mint(n).inv();\n\t\tfor(auto &x:a)x*=iv;\n\
    \t}\n\t// Natural order (normal ntt): after ntt(a), swap a[i] with\n\t// a[rev[i]]\
    \ where rev[i]=(rev[i/2]|(i&1)<<L)/2, L=log2(n).\n\t// Same swap before intt if\
    \ the input is in natural order.\n\tstatic vm conv(vm a,vm b){\n\t\tif(a.empty()||b.empty())return\
    \ {};\n\t\tint s=SZ(a)+SZ(b)-1,n=1;\n\t\twhile(n<s)n*=2;\n\t\ta.resize(n),b.resize(n),ntt(a),ntt(b);\n\
    \t\tfor(int i=0;i<n;i++)a[i]*=b[i];\n\t\tintt(a),a.resize(s);\n\t\treturn a;\n\
    \t}\n\tvm operator()(const vm &a,const vm &b){return conv(a,b);}\n};\n"
  code: "#pragma once\n#include \"src/number-theory/binpow.hpp\"\n#include \"src/number-theory/modint.hpp\"\
    \n\n/**\n * Author: Teetat T.\n * Description: NTT. ntt: DIF, natural in, bit-reversed\
    \ out. intt:\n * DIT, bit-reversed in, natural out, $/n$. In bit-reversed order\n\
    \ * $x \\to -x$ is i\\^{}1 and the first half is the half-size ntt.\n * Time:\
    \ $O(N \\log N)$\n */\n\n// For p < 2^30 there is also e.g. 5 << 25, 7 << 26,\
    \ 479 << 21\n// and 483 << 21 (same root = 62). The last two are > 10^9.\n\ntemplate<class\
    \ mint>\nstruct NTT{\n\tusing vm = vector<mint>;\n\tstatic constexpr mint g=mint::get_root();\n\
    \tstatic_assert(g!=0);\n\tstatic inline vm rt{0,1}; // rt[k+j] = w_{2k}^j\n\t\
    static void prep(int n){\n\t\tfor(int k=SZ(rt);k<n;k*=2){\n\t\t\trt.resize(2*k);\n\
    \t\t\tmint z[]={1,binpow(g,(mint::get_mod()-1)/(2*k))};\n\t\t\tfor(int i=k;i<2*k;i++)rt[i]=rt[i/2]*z[i&1];\n\
    \t\t}\n\t}\n\tstatic void ntt(vm &a){\n\t\tint n=SZ(a);prep(n);\n\t\tfor(int k=n/2;k;k/=2)for(int\
    \ i=0;i<n;i+=2*k)\n\t\t\tfor(int j=0;j<k;j++){\n\t\t\t\tmint &x=a[i+j],&y=a[i+j+k],z=x-y;\n\
    \t\t\t\tx+=y,y=z*rt[j+k];\n\t\t\t}\n\t}\n\t// intt: copy ntt, flip the k loop\
    \ to k=1;k<n;k*=2 and\n\t// use the butterfly z=y*rt[j+k],y=x-z,x+=z; then the\n\
    \t// reverse + scale lines below.\n\tstatic void intt(vm &a){\n\t\tint n=SZ(a);prep(n);\n\
    \t\tfor(int k=1;k<n;k*=2)for(int i=0;i<n;i+=2*k)\n\t\t\tfor(int j=0;j<k;j++){\n\
    \t\t\t\tmint &x=a[i+j],&y=a[i+j+k],z=y*rt[j+k];\n\t\t\t\ty=x-z,x+=z;\n\t\t\t}\n\
    \t\treverse(a.begin()+1,a.end());\n\t\tmint iv=mint(n).inv();\n\t\tfor(auto &x:a)x*=iv;\n\
    \t}\n\t// Natural order (normal ntt): after ntt(a), swap a[i] with\n\t// a[rev[i]]\
    \ where rev[i]=(rev[i/2]|(i&1)<<L)/2, L=log2(n).\n\t// Same swap before intt if\
    \ the input is in natural order.\n\tstatic vm conv(vm a,vm b){\n\t\tif(a.empty()||b.empty())return\
    \ {};\n\t\tint s=SZ(a)+SZ(b)-1,n=1;\n\t\twhile(n<s)n*=2;\n\t\ta.resize(n),b.resize(n),ntt(a),ntt(b);\n\
    \t\tfor(int i=0;i<n;i++)a[i]*=b[i];\n\t\tintt(a),a.resize(s);\n\t\treturn a;\n\
    \t}\n\tvm operator()(const vm &a,const vm &b){return conv(a,b);}\n};\n"
  dependsOn:
  - src/number-theory/binpow.hpp
  - src/number-theory/modint.hpp
  isVerificationFile: false
  path: src/polynomials/ntt.hpp
  requiredBy:
  - src/polynomials/sum-of-powers.hpp
  - src/polynomials/linear-recurrence.hpp
  - src/polynomials/multipoint-evaluation.hpp
  - src/polynomials/taylor-shift.hpp
  - src/polynomials/subproduct-tree.hpp
  - src/polynomials/polynomial-interpolation.hpp
  - src/polynomials/formal-power-series.hpp
  timestamp: '2026-12-09 00:06:27+07:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/polynomials/polynomial-interpolation/polynomial_interpolation.test.cpp
  - verify/polynomials/ntt/convolution_mod.test.cpp
  - verify/polynomials/linear-recurrence/kth_term_of_linearly_recurrent_sequence.test.cpp
  - verify/polynomials/formal-power-series/exp_of_formal_power_series.test.cpp
  - verify/polynomials/formal-power-series/pow_of_formal_power_series.test.cpp
  - verify/polynomials/formal-power-series/log_of_formal_power_series.test.cpp
  - verify/polynomials/formal-power-series/inv_of_formal_power_series.test.cpp
  - verify/polynomials/formal-power-series/sqrt_of_formal_power_series.test.cpp
  - verify/polynomials/taylor-shift/polynomial_taylor_shift.test.cpp
  - verify/polynomials/multipoint-evaluation/multipoint_evaluation.test.cpp
documentation_of: src/polynomials/ntt.hpp
layout: document
redirect_from:
- /library/src/polynomials/ntt.hpp
- /library/src/polynomials/ntt.hpp.html
title: src/polynomials/ntt.hpp
---
