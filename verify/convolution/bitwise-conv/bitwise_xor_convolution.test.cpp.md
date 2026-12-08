---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: src/contest/template.hpp
    title: src/contest/template.hpp
  - icon: ':heavy_check_mark:'
    path: src/convolution/bitwise-conv.hpp
    title: src/convolution/bitwise-conv.hpp
  - icon: ':heavy_check_mark:'
    path: src/number-theory/modint.hpp
    title: src/number-theory/modint.hpp
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/bitwise_xor_convolution
    links:
    - https://judge.yosupo.jp/problem/bitwise_xor_convolution
  bundledCode: "#line 1 \"verify/convolution/bitwise-conv/bitwise_xor_convolution.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/bitwise_xor_convolution\"\n\
    #line 2 \"src/contest/template.hpp\"\n#include<bits/stdc++.h>\n#include<ext/pb_ds/assoc_container.hpp>\n\
    #include<ext/pb_ds/tree_policy.hpp>\n \nusing namespace std;\nusing namespace\
    \ __gnu_pbds;\n\n#define pb push_back\n#define eb emplace_back\n\n#define ALL(a)\
    \ a.begin(),a.end()\n#define RALL(a) a.rbegin(),a.rend()\n#define SORT(a) sort(ALL(a))\n\
    #define RSORT(a) sort(RALL(a))\n#define REV(a) reverse(ALL(a))\n#define UNI(a)\
    \ a.erase(unique(ALL(a)),a.end())\n#define SZ(a) (int)(a.size())\n#define LB(a,x)\
    \ (int)(lower_bound(ALL(a),x)-a.begin())\n#define UB(a,x) (int)(upper_bound(ALL(a),x)-a.begin())\n\
    #define MIN(a) *min_element(ALL(a))\n#define MAX(a) *max_element(ALL(a))\n\nusing\
    \ ll = long long;\nusing db = long double;\nusing i128 = __int128_t;\nusing u32\
    \ = uint32_t;\nusing u64 = uint64_t;\n\nconst int INF=INT_MAX/2;\nconst ll LINF=LLONG_MAX/4;\n\
    const db DINF=numeric_limits<db>::infinity();\nconst int MOD=998244353;\nconst\
    \ int MOD2=1000000007;\nconst db EPS=1e-9;\nconst db PI=acos(db(-1));\n\ntemplate<class\
    \ T>\nusing PQ = priority_queue<T,vector<T>,greater<T>>;\n\ntemplate<class T,class\
    \ U>\nbool chmin(T &a,U b){return b<a?a=b,1:0;}\ntemplate<class T,class U>\nbool\
    \ chmax(T &a,U b){return a<b?a=b,1:0;}\ntemplate<class T,class U>\nT SUM(const\
    \ U &a){return accumulate(ALL(a),T{});}\n\ntemplate<class T>\nusing ordered_set\
    \ = tree<T,null_type,less<T>,rb_tree_tag,\n    tree_order_statistics_node_update>;\n\
    \nll seed=chrono::steady_clock::now().time_since_epoch().count();\nmt19937 rng(seed);\n\
    mt19937_64 rng64(seed);\n#line 2 \"src/number-theory/modint.hpp\"\n\n/**\n * Author:\
    \ Teetat T.\n * Date: 2026-04-15\n * Description: modular arithmetic operations\n\
    \ */\n\ntemplate<int mod,int root=0>\nstruct ModInt{\n    using mint = ModInt;\n\
    \    \n\tstatic_assert(mod>0,\"mod must be positive\");\n\n    int x;\n\n    constexpr\
    \ ModInt():x(0){}\n    constexpr ModInt(ll x):x((x%=mod)<0?x+mod:x){}\n    constexpr\
    \ explicit operator int()const{return x;}\n    constexpr int val()const{return\
    \ x;}\n    constexpr static int get_mod(){return mod;}\n    constexpr static mint\
    \ get_root(){return mint(root);}\n    \n    constexpr mint operator-()const{\n\
    \        mint res;\n        res.x=x?mod-x:0;\n        return res;\n    }\n   \
    \ constexpr mint operator+()const{return *this;}\n\n    constexpr mint inv()const{\n\
    \        int a=x,b=mod,u=1,v=0,q=0;\n        while(b>0){\n            q=a/b;\n\
    \            swap(a-=q*b,b);\n            swap(u-=q*v,v);\n        }\n       \
    \ return mint(u);\n    }\n    constexpr mint pow(ll n)const{\n        mint res=1,a=*this;\n\
    \        for(;n>0;a*=a,n>>=1)if(n&1)res*=a;\n        return res;\n    }\n    constexpr\
    \ mint &operator+=(const mint &o){\n        if((x+=o.x)>=mod)x-=mod;\n       \
    \ return *this;\n    }\n    constexpr mint &operator-=(const mint &o){\n     \
    \   if((x-=o.x)<0)x+=mod;\n        return *this;\n    }\n    constexpr mint &operator*=(const\
    \ mint &o){\n        x=(ll(x)*o.x)%mod;\n        return *this;\n    }\n    constexpr\
    \ mint &operator/=(const mint &o){\n        return *this*=o.inv();\n    }\n\n\
    \    constexpr mint operator+(const mint &o)const{return mint(*this)+=o;}\n  \
    \  constexpr mint operator-(const mint &o)const{return mint(*this)-=o;}\n    constexpr\
    \ mint operator*(const mint &o)const{return mint(*this)*=o;}\n    constexpr mint\
    \ operator/(const mint &o)const{return mint(*this)/=o;}\n\n    constexpr mint\
    \ &operator++(){return *this+=mint(1);}\n    constexpr mint &operator--(){return\
    \ *this-=mint(1);}\n    constexpr mint operator++(int){mint res=*this;*this+=mint(1);return\
    \ res;}\n    constexpr mint operator--(int){mint res=*this;*this-=mint(1);return\
    \ res;}\n    \n    constexpr bool operator==(const mint &o)const{return x==o.x;}\n\
    \    constexpr bool operator!=(const mint &o)const{return x!=o.x;}\n    constexpr\
    \ bool operator<(const mint &o)const{return x<o.x;}\n    \n    friend istream\
    \ &operator>>(istream &is,mint &o){ll x{};is>>x;o=mint(x);return is;}\n    friend\
    \ ostream &operator<<(ostream &os,const mint &o){return os<<o.x;}\n};\nusing mint998\
    \ = ModInt<998244353,3>;\nusing mint107 = ModInt<1000000007>;\n#line 2 \"src/convolution/bitwise-conv.hpp\"\
    \n\n/**\n * Author: Teetat T.\n * Date: 2024-07-29\n * Description: Bitwise AND/OR/XOR\
    \ convolution. $|A|=|B|$ must be\n * equal and a power of 2.\n * Superset zeta:\
    \ $A^\\prime[S]=\\sum_{T\\supseteq S}A[T]$ (AND).\n * Subset zeta: $A^\\prime[S]=\\\
    sum_{T\\subseteq S}A[T]$ (OR).\n * Mobius transforms are their inverses.\n * XOR\
    \ FWHT: $A^\\prime[S]=\\sum_T(-1)^{|S\\&T|}A[T]$.\n * Time: $O(N\\log N)$.\n */\n\
    \ntemplate<class T> void superset_zeta(vector<T> &a){\n    int n=SZ(a);assert(n==(n&-n));\n\
    \    for(int i=1;i<n;i<<=1)for(int j=n;j--;)if(j&i)a[j^i]+=a[j];\n}\ntemplate<class\
    \ T> void superset_mobius(vector<T> &a){\n    int n=SZ(a);assert(n==(n&-n));\n\
    \    for(int i=n;i>>=1;)for(int j=n;j--;)if(j&i)a[j^i]-=a[j];\n}\ntemplate<class\
    \ T> void subset_zeta(vector<T> &a){\n    int n=SZ(a);assert(n==(n&-n));\n   \
    \ for(int i=1;i<n;i<<=1)for(int j=n;j--;)if(j&i)a[j]+=a[j^i];\n}\ntemplate<class\
    \ T> void subset_mobius(vector<T> &a){\n    int n=SZ(a);assert(n==(n&-n));\n \
    \   for(int i=n;i>>=1;)for(int j=n;j--;)if(j&i)a[j]-=a[j^i];\n}\ntemplate<class\
    \ T> void fwht(vector<T> &a){\n    int n=SZ(a);assert(n==(n&-n));\n    for(int\
    \ i=1;i<n;i<<=1)for(int j=n;j--;)if(j&i){\n        T &u=a[j^i],&v=a[j];tie(u,v)=make_pair(u+v,u-v);\n\
    \    }\n}\ntemplate<class T> vector<T> and_conv(vector<T> a,vector<T> b){\n  \
    \  superset_zeta(a);superset_zeta(b);\n    for(int i=0;i<SZ(a);i++)a[i]*=b[i];\n\
    \    superset_mobius(a);return a;\n}\ntemplate<class T> vector<T> or_conv(vector<T>\
    \ a,vector<T> b){\n    subset_zeta(a);subset_zeta(b);\n    for(int i=0;i<SZ(a);i++)a[i]*=b[i];\n\
    \    subset_mobius(a);return a;\n}\ntemplate<class T> vector<T> xor_conv(vector<T>\
    \ a,vector<T> b){\n    int n=SZ(a);fwht(a);fwht(b);\n    for(int i=0;i<n;i++)a[i]*=b[i];\n\
    \    fwht(a);T d=T(1)/T(n);\n    if(d==T(0))for(auto &x:a)x/=n;else for(auto &x:a)x*=d;\n\
    \    return a;\n}\n#line 5 \"verify/convolution/bitwise-conv/bitwise_xor_convolution.test.cpp\"\
    \n\nusing mint = mint998;\n\nint main(){\n    cin.tie(nullptr)->sync_with_stdio(false);\n\
    \    int n;\n    cin >> n;\n    vector<mint> a(1<<n),b(1<<n);\n    for(auto &x:a)cin\
    \ >> x;\n    for(auto &x:b)cin >> x;\n    auto c=xor_conv(a,b);\n    for(int i=0;i<(1<<n);i++)cout\
    \ << c[i] << \" \\n\"[i+1==(1<<n)];\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/bitwise_xor_convolution\"\
    \n#include \"src/contest/template.hpp\"\n#include \"src/number-theory/modint.hpp\"\
    \n#include \"src/convolution/bitwise-conv.hpp\"\n\nusing mint = mint998;\n\nint\
    \ main(){\n    cin.tie(nullptr)->sync_with_stdio(false);\n    int n;\n    cin\
    \ >> n;\n    vector<mint> a(1<<n),b(1<<n);\n    for(auto &x:a)cin >> x;\n    for(auto\
    \ &x:b)cin >> x;\n    auto c=xor_conv(a,b);\n    for(int i=0;i<(1<<n);i++)cout\
    \ << c[i] << \" \\n\"[i+1==(1<<n)];\n}\n"
  dependsOn:
  - src/contest/template.hpp
  - src/number-theory/modint.hpp
  - src/convolution/bitwise-conv.hpp
  isVerificationFile: true
  path: verify/convolution/bitwise-conv/bitwise_xor_convolution.test.cpp
  requiredBy: []
  timestamp: '2026-12-09 00:06:27+07:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/convolution/bitwise-conv/bitwise_xor_convolution.test.cpp
layout: document
redirect_from:
- /verify/verify/convolution/bitwise-conv/bitwise_xor_convolution.test.cpp
- /verify/verify/convolution/bitwise-conv/bitwise_xor_convolution.test.cpp.html
title: verify/convolution/bitwise-conv/bitwise_xor_convolution.test.cpp
---
