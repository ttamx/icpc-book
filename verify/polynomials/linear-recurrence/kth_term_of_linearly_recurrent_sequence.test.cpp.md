---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: src/contest/template.hpp
    title: src/contest/template.hpp
  - icon: ':heavy_check_mark:'
    path: src/number-theory/binpow.hpp
    title: src/number-theory/binpow.hpp
  - icon: ':heavy_check_mark:'
    path: src/number-theory/modint.hpp
    title: src/number-theory/modint.hpp
  - icon: ':heavy_check_mark:'
    path: src/polynomials/linear-recurrence.hpp
    title: src/polynomials/linear-recurrence.hpp
  - icon: ':heavy_check_mark:'
    path: src/polynomials/ntt.hpp
    title: src/polynomials/ntt.hpp
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/kth_term_of_linearly_recurrent_sequence
    links:
    - https://judge.yosupo.jp/problem/kth_term_of_linearly_recurrent_sequence
  bundledCode: "#line 1 \"verify/polynomials/linear-recurrence/kth_term_of_linearly_recurrent_sequence.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/kth_term_of_linearly_recurrent_sequence\"\
    \n#line 2 \"src/contest/template.hpp\"\n#include<bits/stdc++.h>\n#include<ext/pb_ds/assoc_container.hpp>\n\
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
    mt19937_64 rng64(seed);\n#line 2 \"src/number-theory/binpow.hpp\"\n\n/**\n * Author:\
    \ Teetat T.\n * Date: 2024-01-15\n * Description: n-th power using divide and\
    \ conquer\n * Time: $O(\\log b)$\n */\n\ntemplate<class T>\nconstexpr T binpow(T\
    \ a,ll b){\n    T res=1;\n    for(;b>0;b>>=1,a*=a)if(b&1)res*=a;\n    return res;\n\
    }\n\n#line 2 \"src/number-theory/modint.hpp\"\n\n/**\n * Author: Teetat T.\n *\
    \ Date: 2026-04-15\n * Description: modular arithmetic operations\n */\n\ntemplate<int\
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
    \t}\n\tvm operator()(const vm &a,const vm &b){return conv(a,b);}\n};\n#line 3\
    \ \"src/polynomials/linear-recurrence.hpp\"\n\n/**\n * Author: Teetat T.\n * Description:\
    \ $k$-th term of $a_i = \\sum_{j=1}^{L} c_{j-1} a_{i-j}$\n * given $a_0, \\dots,\
    \ a_{L-1}$ (Bostan-Mori, $a_k = [x^k] P/Q$).\n * Given only the first $2L$ terms\
    \ $s$, combine with Berlekamp-Massey.\n * Usage: linear_recurrence<mint>({0,1},{1,1},10)\
    \ // 55\n * linear_recurrence(s,berlekamp_massey(s),k)\n * Time: $O(L \\log L\
    \ \\log k)$\n */\n\ntemplate<class mint>\nmint linear_recurrence(const vector<mint>\
    \ &a,\n    const vector<mint> &c,ll k){\n    if(k<SZ(a))return a[k];\n    int\
    \ L=SZ(c),n=2;\n    if(!L)return 0;\n    while(n<=2*L)n*=2;\n    vector<mint>\
    \ P(n),Q(n),A(n),B(n);\n    Q[0]=1;\n    for(int i=0;i<L;i++)Q[i+1]=-c[i];\n \
    \   auto t=NTT<mint>::conv(vector<mint>(a.begin(),\n        a.begin()+L),vector<mint>(Q.begin(),Q.begin()+L+1));\n\
    \    copy(t.begin(),t.begin()+L,P.begin());\n    for(;k;k>>=1){\n        NTT<mint>::ntt(P),NTT<mint>::ntt(Q);\n\
    \        for(int i=0;i<n;i++){ // Q(-x) <-> i^1 (bit-reversed)\n            A[i]=P[i]*Q[i^1],B[i]=Q[i]*Q[i^1];\n\
    \        }\n        NTT<mint>::intt(A),NTT<mint>::intt(B);\n        fill(ALL(P),0),fill(ALL(Q),0);\n\
    \        for(int i=0;i<L;i++)P[i]=A[2*i+(k&1)];\n        for(int i=0;i<=L;i++)Q[i]=B[2*i];\n\
    \    }\n    return P[0];\n}\n#line 4 \"verify/polynomials/linear-recurrence/kth_term_of_linearly_recurrent_sequence.test.cpp\"\
    \n\nusing mint = mint998;\n\nint main(){\n    cin.tie(nullptr)->sync_with_stdio(false);\n\
    \    int d;\n    ll k;\n    cin >> d >> k;\n    vector<mint> a(d),c(d);\n    for(auto\
    \ &x:a)cin >> x;\n    for(auto &x:c)cin >> x;\n    cout << linear_recurrence(a,c,k)\
    \ << \"\\n\";\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/kth_term_of_linearly_recurrent_sequence\"\
    \n#include \"src/contest/template.hpp\"\n#include \"src/polynomials/linear-recurrence.hpp\"\
    \n\nusing mint = mint998;\n\nint main(){\n    cin.tie(nullptr)->sync_with_stdio(false);\n\
    \    int d;\n    ll k;\n    cin >> d >> k;\n    vector<mint> a(d),c(d);\n    for(auto\
    \ &x:a)cin >> x;\n    for(auto &x:c)cin >> x;\n    cout << linear_recurrence(a,c,k)\
    \ << \"\\n\";\n}\n"
  dependsOn:
  - src/contest/template.hpp
  - src/polynomials/linear-recurrence.hpp
  - src/polynomials/ntt.hpp
  - src/number-theory/binpow.hpp
  - src/number-theory/modint.hpp
  isVerificationFile: true
  path: verify/polynomials/linear-recurrence/kth_term_of_linearly_recurrent_sequence.test.cpp
  requiredBy: []
  timestamp: '2026-12-09 00:06:27+07:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/polynomials/linear-recurrence/kth_term_of_linearly_recurrent_sequence.test.cpp
layout: document
redirect_from:
- /verify/verify/polynomials/linear-recurrence/kth_term_of_linearly_recurrent_sequence.test.cpp
- /verify/verify/polynomials/linear-recurrence/kth_term_of_linearly_recurrent_sequence.test.cpp.html
title: verify/polynomials/linear-recurrence/kth_term_of_linearly_recurrent_sequence.test.cpp
---
