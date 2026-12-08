---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: src/number-theory/binpow.hpp
    title: src/number-theory/binpow.hpp
  - icon: ':heavy_check_mark:'
    path: src/number-theory/mod-sqrt.hpp
    title: src/number-theory/mod-sqrt.hpp
  - icon: ':heavy_check_mark:'
    path: src/number-theory/modint.hpp
    title: src/number-theory/modint.hpp
  - icon: ':heavy_check_mark:'
    path: src/polynomials/ntt.hpp
    title: src/polynomials/ntt.hpp
  _extendedRequiredBy:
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
    path: verify/polynomials/multipoint-evaluation/multipoint_evaluation.test.cpp
    title: verify/polynomials/multipoint-evaluation/multipoint_evaluation.test.cpp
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
    \t}\n\tvm operator()(const vm &a,const vm &b){return conv(a,b);}\n};\n#line 2\
    \ \"src/number-theory/mod-sqrt.hpp\"\n\n/**\n * Author: Teetat T.\n * Description:\
    \ Tonelli-Shanks. Returns $x$ with\n *  $x^2 \\equiv a \\pmod p$ for prime $p$\
    \ (the other root is $p-x$),\n *  or $-1$ if $a$ is not a quadratic residue.\n\
    \ * Usage: mod_sqrt(2,7); // 3 or 4\n * Time: $O(\\log^2 p)$\n */\n\nll mod_sqrt(ll\
    \ a,ll p){\n    auto mul=[&](ll x,ll y){return ll(i128(x)*y%p);};\n    auto pw=[&](ll\
    \ b,ll e){\n        ll r=1;\n        for(;e;b=mul(b,b),e>>=1)if(e&1)r=mul(r,b);\n\
    \        return r;\n    };\n    a%=p;\n    if(a<0)a+=p;\n    if(a==0||p==2)return\
    \ a;\n    if(pw(a,(p-1)/2)!=1)return -1;\n    ll s=p-1,r=0,z=2;\n    while(s%2==0)s/=2,r++;\n\
    \    while(pw(z,(p-1)/2)!=p-1)z++;\n    ll x=pw(a,(s+1)/2),b=pw(a,s),g=pw(z,s);\n\
    \    while(b!=1){\n        ll t=b,m=0;\n        while(t!=1)t=mul(t,t),m++;\n \
    \       ll gs=pw(g,1LL<<(r-m-1));\n        g=mul(gs,gs),x=mul(x,gs),b=mul(b,g),r=m;\n\
    \    }\n    return x;\n}\n#line 4 \"src/polynomials/formal-power-series.hpp\"\n\
    \n/**\n * Author: Teetat T.\n * Date: 2024-03-17\n * Description: basic operations\
    \ of formal power series\n */\n\ntemplate<class mint>\nstruct FormalPowerSeries:vector<mint>{\n\
    \    using vector<mint>::vector;\n    using FPS = FormalPowerSeries;\n\n    FPS\
    \ &operator+=(const FPS &r){\n        if(r.size()>this->size())this->resize(r.size());\n\
    \        for(int i=0;i<r.size();i++)(*this)[i]+=r[i];\n        return *this;\n\
    \    }\n    FPS &operator+=(const mint &r){\n        if(this->empty())this->resize(1);\n\
    \        (*this)[0]+=r;\n        return *this;\n    }\n    FPS &operator-=(const\
    \ FPS &r){\n        if(r.size()>this->size())this->resize(r.size());\n       \
    \ for(int i=0;i<r.size();i++)(*this)[i]-=r[i];\n        return *this;\n    }\n\
    \    FPS &operator-=(const mint &r){\n        if(this->empty())this->resize(1);\n\
    \        (*this)[0]-=r;\n        return *this;\n    }\n    FPS &operator*=(const\
    \ FPS &r){\n        auto res=NTT<mint>()(*this,r);\n        return *this=FPS(res.begin(),res.end());\n\
    \    }\n    FPS &operator*=(const mint &r){\n        for(auto &a:*this)a*=r;\n\
    \        return *this;\n    }\n    FPS &operator/=(const FPS &r){ // r.back()!=0\n\
    \        if(this->size()<r.size())return *this=FPS();\n        int n=this->size()-r.size()+1;\n\
    \        auto q=rev().pre(n)*r.rev().inv(n);\n        return *this=q.pre(n).rev();\n\
    \    }\n    FPS &operator%=(const FPS &r){\n        *this-=*this/r*r;\n      \
    \  return *this=pre(r.size()-1).shrink();\n    }\n\n    friend FPS operator+(FPS\
    \ l,const FPS &r){return l+=r;}\n    friend FPS operator+(FPS l,const mint &r){return\
    \ l+=r;}\n    friend FPS operator+(const mint &l,FPS r){return r+=l;}\n    friend\
    \ FPS operator-(FPS l,const FPS &r){return l-=r;}\n    friend FPS operator-(FPS\
    \ l,const mint &r){return l-=r;}\n    friend FPS operator-(const mint &l,FPS r){return\
    \ -(r-l);}\n    friend FPS operator*(FPS l,const FPS &r){return l*=r;}\n    friend\
    \ FPS operator*(FPS l,const mint &r){return l*=r;}\n    friend FPS operator*(const\
    \ mint &l,FPS r){return r*=l;}\n    friend FPS operator/(FPS l,const FPS &r){return\
    \ l/=r;}\n    friend FPS operator%(FPS l,const FPS &r){return l%=r;}\n\n    FPS\
    \ operator-()const{return (*this)*-1;}\n\n    FPS rev()const{\n        FPS res(*this);\n\
    \        reverse(res.begin(),res.end());\n        return res;\n    }\n    FPS\
    \ pre(int sz)const{\n        int k=min(int(this->size()),sz);\n        FPS res(this->begin(),this->begin()+k);\n\
    \        res.resize(sz);\n        return res;\n    }\n    FPS shrink()const{\n\
    \        FPS res(*this);\n        while(!res.empty()&&res.back()==mint{})res.pop_back();\n\
    \        return res;\n    }\n    FPS operator>>(int sz)const{\n        if(this->size()<=sz)return\
    \ {};\n        FPS res(*this);\n        res.erase(res.begin(),res.begin()+sz);\n\
    \        return res;\n    }\n    FPS operator<<(int sz)const{\n        FPS res(*this);\n\
    \        res.insert(res.begin(),sz,mint{});\n        return res;\n    }\n    FPS\
    \ diff()const{\n        const int n=this->size();\n        FPS res(max(0,n-1));\n\
    \        for(int i=1;i<n;i++)res[i-1]=(*this)[i]*mint(i);\n        return res;\n\
    \    }\n    FPS integral()const{\n        const int n=this->size();\n        FPS\
    \ res(n+1);\n        res[0]=0;\n        if(n>0)res[1]=1;\n        ll mod=mint::get_mod();\n\
    \        for(int i=2;i<=n;i++)res[i]=(-res[mod%i])*(mod/i);\n        for(int i=0;i<n;i++)res[i+1]*=(*this)[i];\n\
    \        return res;\n    }\n    mint eval(const mint &x)const{\n        mint\
    \ res=0,w=1;\n        for(auto &a:*this)res+=a*w,w*=x;\n        return res;\n\
    \    }\n\n    // Newton with NTT reuse: ntt of size 2m on f mod x^{2m},\n    //\
    \ wrap-around garbage only lands in the discarded half.\n    FPS inv(int deg=-1)const{\n\
    \        assert(!this->empty()&&(*this)[0]!=mint(0));\n        if(deg==-1)deg=this->size();\n\
    \        using N=NTT<mint>;\n        FPS g{(*this)[0].inv()};\n        for(int\
    \ m=1;m<deg;m*=2){\n            FPS f=pre(2*m),h=g;\n            h.resize(2*m),N::ntt(f),N::ntt(h);\n\
    \            for(int i=0;i<2*m;i++)f[i]*=h[i];\n            N::intt(f),fill(f.begin(),f.begin()+m,0);\n\
    \            N::ntt(f);\n            for(int i=0;i<2*m;i++)f[i]*=-h[i];\n    \
    \        N::intt(f),g.insert(g.end(),f.begin()+m,f.end());\n        }\n      \
    \  return g.pre(deg);\n    }\n    FPS log(int deg=-1)const{\n        assert(!this->empty()&&(*this)[0]==mint(1));\n\
    \        if(deg==-1)deg=this->size();\n        auto d=pre(deg).diff()*inv(deg);\n\
    \        return d.pre(deg-1).integral();\n    }\n    // f=exp(h) mod x^m, g=1/f\
    \ mod x^{m/2}, G=ntt_m(g).\n    // F[0,m) = ntt_m(f) since ntt output is bit-reversed.\n\
    \    FPS exp(int deg=-1)const{\n        assert(this->empty()||(*this)[0]==mint(0));\n\
    \        if(deg==-1)deg=this->size();\n        using N=NTT<mint>;\n        FPS\
    \ f{1,pre(2)[1]},g{1},G{1,1};\n        for(int m=2;m<deg;m*=2){\n            FPS\
    \ F=f,z(m),x=pre(m).diff();\n            F.resize(2*m),N::ntt(F);\n          \
    \  for(int i=0;i<m;i++)z[i]=F[i]*G[i]; // g: m/2 -> m\n            N::intt(z),fill(z.begin(),z.begin()+m/2,0);\n\
    \            N::ntt(z);\n            for(int i=0;i<m;i++)z[i]*=-G[i];\n      \
    \      N::intt(z),g.insert(g.end(),z.begin()+m/2,z.end());\n            G=g,G.resize(2*m),N::ntt(G);\n\
    \            x.resize(m),N::ntt(x); // x = f*h' - f'\n            for(int i=0;i<m;i++)x[i]*=F[i];\n\
    \            N::intt(x),x-=f.diff(),x.resize(2*m);\n            for(int i=0;i<m-1;i++)x[m+i]=x[i],x[i]=0;\n\
    \            N::ntt(x); // x = h - int(h' + g*(f'-f*h'))\n            for(int\
    \ i=0;i<2*m;i++)x[i]*=G[i];\n            N::intt(x),x.pop_back(),x=x.integral()+pre(2*m);\n\
    \            fill(x.begin(),x.begin()+m,0),N::ntt(x);\n            for(int i=0;i<2*m;i++)x[i]*=F[i];\n\
    \            N::intt(x),f.insert(f.end(),x.begin()+m,x.end());\n        }\n  \
    \      return f.pre(deg);\n    }\n    // {} if no sqrt. Q <- (Q + P/Q)/2 on P\
    \ = f / x^i.\n    FPS sqrt(int deg=-1)const{\n        if(deg==-1)deg=this->size();\n\
    \        int i=0;\n        while(i<deg&&i<this->size()&&(*this)[i]==mint(0))i++;\n\
    \        if(i>=deg)return FPS(deg);\n        ll r=mod_sqrt((*this)[i].val(),mint::get_mod());\n\
    \        if(i%2||r<0)return {};\n        int d=deg-i/2;\n        FPS p=(*this>>i).pre(d),q{mint(r)};\n\
    \        mint h=mint(2).inv();\n        for(int m=1;m<d;m*=2)\n            q=(q+p.pre(2*m)*q.inv(2*m)).pre(2*m)*h;\n\
    \        return q.pre(d)<<(i/2);\n    }\n    FPS pow(ll k,int deg=-1)const{\n\
    \        const int n=this->size();\n        if(deg==-1)deg=n;\n        if(k==0){\n\
    \            FPS res(deg);\n            if(deg)res[0]=mint(1);\n            return\
    \ res;\n        }\n        for(int i=0;i<n;i++){\n            if(__int128_t(i)*k>=deg)return\
    \ FPS(deg,mint(0));\n            if((*this)[i]==mint(0))continue;\n          \
    \  int d=deg-i*k; // only d terms survive the shift\n            mint c=(*this)[i];\n\
    \            FPS res=((*this>>i).pre(d)*c.inv()).log(d);\n            return ((res*k).exp(d)*binpow(c,k))<<(i*k);\n\
    \        }\n        return FPS(deg,mint(0));\n    }\n};\n"
  code: "#pragma once\n#include \"src/polynomials/ntt.hpp\"\n#include \"src/number-theory/mod-sqrt.hpp\"\
    \n\n/**\n * Author: Teetat T.\n * Date: 2024-03-17\n * Description: basic operations\
    \ of formal power series\n */\n\ntemplate<class mint>\nstruct FormalPowerSeries:vector<mint>{\n\
    \    using vector<mint>::vector;\n    using FPS = FormalPowerSeries;\n\n    FPS\
    \ &operator+=(const FPS &r){\n        if(r.size()>this->size())this->resize(r.size());\n\
    \        for(int i=0;i<r.size();i++)(*this)[i]+=r[i];\n        return *this;\n\
    \    }\n    FPS &operator+=(const mint &r){\n        if(this->empty())this->resize(1);\n\
    \        (*this)[0]+=r;\n        return *this;\n    }\n    FPS &operator-=(const\
    \ FPS &r){\n        if(r.size()>this->size())this->resize(r.size());\n       \
    \ for(int i=0;i<r.size();i++)(*this)[i]-=r[i];\n        return *this;\n    }\n\
    \    FPS &operator-=(const mint &r){\n        if(this->empty())this->resize(1);\n\
    \        (*this)[0]-=r;\n        return *this;\n    }\n    FPS &operator*=(const\
    \ FPS &r){\n        auto res=NTT<mint>()(*this,r);\n        return *this=FPS(res.begin(),res.end());\n\
    \    }\n    FPS &operator*=(const mint &r){\n        for(auto &a:*this)a*=r;\n\
    \        return *this;\n    }\n    FPS &operator/=(const FPS &r){ // r.back()!=0\n\
    \        if(this->size()<r.size())return *this=FPS();\n        int n=this->size()-r.size()+1;\n\
    \        auto q=rev().pre(n)*r.rev().inv(n);\n        return *this=q.pre(n).rev();\n\
    \    }\n    FPS &operator%=(const FPS &r){\n        *this-=*this/r*r;\n      \
    \  return *this=pre(r.size()-1).shrink();\n    }\n\n    friend FPS operator+(FPS\
    \ l,const FPS &r){return l+=r;}\n    friend FPS operator+(FPS l,const mint &r){return\
    \ l+=r;}\n    friend FPS operator+(const mint &l,FPS r){return r+=l;}\n    friend\
    \ FPS operator-(FPS l,const FPS &r){return l-=r;}\n    friend FPS operator-(FPS\
    \ l,const mint &r){return l-=r;}\n    friend FPS operator-(const mint &l,FPS r){return\
    \ -(r-l);}\n    friend FPS operator*(FPS l,const FPS &r){return l*=r;}\n    friend\
    \ FPS operator*(FPS l,const mint &r){return l*=r;}\n    friend FPS operator*(const\
    \ mint &l,FPS r){return r*=l;}\n    friend FPS operator/(FPS l,const FPS &r){return\
    \ l/=r;}\n    friend FPS operator%(FPS l,const FPS &r){return l%=r;}\n\n    FPS\
    \ operator-()const{return (*this)*-1;}\n\n    FPS rev()const{\n        FPS res(*this);\n\
    \        reverse(res.begin(),res.end());\n        return res;\n    }\n    FPS\
    \ pre(int sz)const{\n        int k=min(int(this->size()),sz);\n        FPS res(this->begin(),this->begin()+k);\n\
    \        res.resize(sz);\n        return res;\n    }\n    FPS shrink()const{\n\
    \        FPS res(*this);\n        while(!res.empty()&&res.back()==mint{})res.pop_back();\n\
    \        return res;\n    }\n    FPS operator>>(int sz)const{\n        if(this->size()<=sz)return\
    \ {};\n        FPS res(*this);\n        res.erase(res.begin(),res.begin()+sz);\n\
    \        return res;\n    }\n    FPS operator<<(int sz)const{\n        FPS res(*this);\n\
    \        res.insert(res.begin(),sz,mint{});\n        return res;\n    }\n    FPS\
    \ diff()const{\n        const int n=this->size();\n        FPS res(max(0,n-1));\n\
    \        for(int i=1;i<n;i++)res[i-1]=(*this)[i]*mint(i);\n        return res;\n\
    \    }\n    FPS integral()const{\n        const int n=this->size();\n        FPS\
    \ res(n+1);\n        res[0]=0;\n        if(n>0)res[1]=1;\n        ll mod=mint::get_mod();\n\
    \        for(int i=2;i<=n;i++)res[i]=(-res[mod%i])*(mod/i);\n        for(int i=0;i<n;i++)res[i+1]*=(*this)[i];\n\
    \        return res;\n    }\n    mint eval(const mint &x)const{\n        mint\
    \ res=0,w=1;\n        for(auto &a:*this)res+=a*w,w*=x;\n        return res;\n\
    \    }\n\n    // Newton with NTT reuse: ntt of size 2m on f mod x^{2m},\n    //\
    \ wrap-around garbage only lands in the discarded half.\n    FPS inv(int deg=-1)const{\n\
    \        assert(!this->empty()&&(*this)[0]!=mint(0));\n        if(deg==-1)deg=this->size();\n\
    \        using N=NTT<mint>;\n        FPS g{(*this)[0].inv()};\n        for(int\
    \ m=1;m<deg;m*=2){\n            FPS f=pre(2*m),h=g;\n            h.resize(2*m),N::ntt(f),N::ntt(h);\n\
    \            for(int i=0;i<2*m;i++)f[i]*=h[i];\n            N::intt(f),fill(f.begin(),f.begin()+m,0);\n\
    \            N::ntt(f);\n            for(int i=0;i<2*m;i++)f[i]*=-h[i];\n    \
    \        N::intt(f),g.insert(g.end(),f.begin()+m,f.end());\n        }\n      \
    \  return g.pre(deg);\n    }\n    FPS log(int deg=-1)const{\n        assert(!this->empty()&&(*this)[0]==mint(1));\n\
    \        if(deg==-1)deg=this->size();\n        auto d=pre(deg).diff()*inv(deg);\n\
    \        return d.pre(deg-1).integral();\n    }\n    // f=exp(h) mod x^m, g=1/f\
    \ mod x^{m/2}, G=ntt_m(g).\n    // F[0,m) = ntt_m(f) since ntt output is bit-reversed.\n\
    \    FPS exp(int deg=-1)const{\n        assert(this->empty()||(*this)[0]==mint(0));\n\
    \        if(deg==-1)deg=this->size();\n        using N=NTT<mint>;\n        FPS\
    \ f{1,pre(2)[1]},g{1},G{1,1};\n        for(int m=2;m<deg;m*=2){\n            FPS\
    \ F=f,z(m),x=pre(m).diff();\n            F.resize(2*m),N::ntt(F);\n          \
    \  for(int i=0;i<m;i++)z[i]=F[i]*G[i]; // g: m/2 -> m\n            N::intt(z),fill(z.begin(),z.begin()+m/2,0);\n\
    \            N::ntt(z);\n            for(int i=0;i<m;i++)z[i]*=-G[i];\n      \
    \      N::intt(z),g.insert(g.end(),z.begin()+m/2,z.end());\n            G=g,G.resize(2*m),N::ntt(G);\n\
    \            x.resize(m),N::ntt(x); // x = f*h' - f'\n            for(int i=0;i<m;i++)x[i]*=F[i];\n\
    \            N::intt(x),x-=f.diff(),x.resize(2*m);\n            for(int i=0;i<m-1;i++)x[m+i]=x[i],x[i]=0;\n\
    \            N::ntt(x); // x = h - int(h' + g*(f'-f*h'))\n            for(int\
    \ i=0;i<2*m;i++)x[i]*=G[i];\n            N::intt(x),x.pop_back(),x=x.integral()+pre(2*m);\n\
    \            fill(x.begin(),x.begin()+m,0),N::ntt(x);\n            for(int i=0;i<2*m;i++)x[i]*=F[i];\n\
    \            N::intt(x),f.insert(f.end(),x.begin()+m,x.end());\n        }\n  \
    \      return f.pre(deg);\n    }\n    // {} if no sqrt. Q <- (Q + P/Q)/2 on P\
    \ = f / x^i.\n    FPS sqrt(int deg=-1)const{\n        if(deg==-1)deg=this->size();\n\
    \        int i=0;\n        while(i<deg&&i<this->size()&&(*this)[i]==mint(0))i++;\n\
    \        if(i>=deg)return FPS(deg);\n        ll r=mod_sqrt((*this)[i].val(),mint::get_mod());\n\
    \        if(i%2||r<0)return {};\n        int d=deg-i/2;\n        FPS p=(*this>>i).pre(d),q{mint(r)};\n\
    \        mint h=mint(2).inv();\n        for(int m=1;m<d;m*=2)\n            q=(q+p.pre(2*m)*q.inv(2*m)).pre(2*m)*h;\n\
    \        return q.pre(d)<<(i/2);\n    }\n    FPS pow(ll k,int deg=-1)const{\n\
    \        const int n=this->size();\n        if(deg==-1)deg=n;\n        if(k==0){\n\
    \            FPS res(deg);\n            if(deg)res[0]=mint(1);\n            return\
    \ res;\n        }\n        for(int i=0;i<n;i++){\n            if(__int128_t(i)*k>=deg)return\
    \ FPS(deg,mint(0));\n            if((*this)[i]==mint(0))continue;\n          \
    \  int d=deg-i*k; // only d terms survive the shift\n            mint c=(*this)[i];\n\
    \            FPS res=((*this>>i).pre(d)*c.inv()).log(d);\n            return ((res*k).exp(d)*binpow(c,k))<<(i*k);\n\
    \        }\n        return FPS(deg,mint(0));\n    }\n};"
  dependsOn:
  - src/polynomials/ntt.hpp
  - src/number-theory/binpow.hpp
  - src/number-theory/modint.hpp
  - src/number-theory/mod-sqrt.hpp
  isVerificationFile: false
  path: src/polynomials/formal-power-series.hpp
  requiredBy:
  - src/polynomials/sum-of-powers.hpp
  - src/polynomials/multipoint-evaluation.hpp
  - src/polynomials/taylor-shift.hpp
  - src/polynomials/subproduct-tree.hpp
  - src/polynomials/polynomial-interpolation.hpp
  timestamp: '2026-12-09 00:06:27+07:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/polynomials/polynomial-interpolation/polynomial_interpolation.test.cpp
  - verify/polynomials/formal-power-series/exp_of_formal_power_series.test.cpp
  - verify/polynomials/formal-power-series/pow_of_formal_power_series.test.cpp
  - verify/polynomials/formal-power-series/log_of_formal_power_series.test.cpp
  - verify/polynomials/formal-power-series/inv_of_formal_power_series.test.cpp
  - verify/polynomials/formal-power-series/sqrt_of_formal_power_series.test.cpp
  - verify/polynomials/taylor-shift/polynomial_taylor_shift.test.cpp
  - verify/polynomials/multipoint-evaluation/multipoint_evaluation.test.cpp
documentation_of: src/polynomials/formal-power-series.hpp
layout: document
redirect_from:
- /library/src/polynomials/formal-power-series.hpp
- /library/src/polynomials/formal-power-series.hpp.html
title: src/polynomials/formal-power-series.hpp
---
