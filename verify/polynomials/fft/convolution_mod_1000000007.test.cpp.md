---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: src/contest/template.hpp
    title: src/contest/template.hpp
  - icon: ':heavy_check_mark:'
    path: src/polynomials/fft.hpp
    title: src/polynomials/fft.hpp
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/convolution_mod_1000000007
    links:
    - https://judge.yosupo.jp/problem/convolution_mod_1000000007
  bundledCode: "#line 1 \"verify/polynomials/fft/convolution_mod_1000000007.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/convolution_mod_1000000007\"\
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
    mt19937_64 rng64(seed);\n#line 2 \"src/polynomials/fft.hpp\"\n\n/**\n * Author:\
    \ Teetat T.\n * Date: 2024-03-17\n * Description: FFT. conv: exact if values fit\
    \ in double\n * ($N \\log N \\max|a| \\max|b| < 9 \\cdot 10^{14}$, more in practice).\n\
    \ * convMod: any mod $< 2^{31}$, inputs in $[0, mod)$, $N \\le 2^{20}$.\n * Roots\
    \ are computed in long double once and cached.\n * Time: $O(N \\log N)$\n */\n\
    \ntemplate<class T=ll,int mod=0>\nstruct FFT{\n\tusing vt = vector<T>;\n\tusing\
    \ cd = complex<double>;\n\tusing vc = vector<cd>;\n\tstatic void fft(vc &a){\n\
    \t\tint n=SZ(a),L=31-__builtin_clz(n);\n\t\tstatic vector<complex<db>> R(2,1);\n\
    \t\tstatic vc rt(2,1);\n\t\tfor(static int k=2;k<n;k*=2){\n\t\t\tR.resize(n),rt.resize(n);\n\
    \t\t\tauto x=polar(db(1),PI/k);\n\t\t\tfor(int i=k;i<2*k;i++)\n\t\t\t\trt[i]=R[i]=i&1?R[i/2]*x:R[i/2];\n\
    \t\t}\n\t\tvector<int> rev(n);\n\t\tfor(int i=0;i<n;i++)rev[i]=(rev[i/2]|(i&1)<<L)/2;\n\
    \t\tfor(int i=0;i<n;i++)if(i<rev[i])swap(a[i],a[rev[i]]);\n\t\tfor(int k=1;k<n;k*=2)for(int\
    \ i=0;i<n;i+=2*k)\n\t\t\tfor(int j=0;j<k;j++){ // z=rt[j+k]*a[i+j+k]\n\t\t\t\t\
    auto x=(double*)&rt[j+k],y=(double*)&a[i+j+k];\n\t\t\t\tcd z(x[0]*y[0]-x[1]*y[1],x[0]*y[1]+x[1]*y[0]);\n\
    \t\t\t\ta[i+j+k]=a[i+j]-z,a[i+j]+=z;\n\t\t\t}\n\t}\n\tstatic vt conv(const vt\
    \ &a,const vt &b){\n\t\tif(a.empty()||b.empty())return {};\n\t\tvt res(SZ(a)+SZ(b)-1);\n\
    \t\tint n=1;\n\t\twhile(n<SZ(res))n*=2;\n\t\tvc in(n),out(n);\n\t\tcopy(ALL(a),in.begin());\n\
    \t\tfor(int i=0;i<SZ(b);i++)in[i].imag(b[i]);\n\t\tfft(in);\n\t\tfor(auto &x:in)x*=x;\n\
    \t\tfor(int i=0;i<n;i++)out[i]=in[-i&(n-1)]-conj(in[i]);\n\t\tfft(out);\n\t\t\
    for(int i=0;i<SZ(res);i++){\n\t\t\tdouble x=imag(out[i])/(4*n);\n\t\t\tres[i]=is_integral_v<T>?T(llround(x)):T(x);\n\
    \t\t}\n\t\treturn res;\n\t}\n\tstatic vt convMod(const vt &a,const vt &b){\n\t\
    \tstatic_assert(mod>0);\n\t\tif(a.empty()||b.empty())return {};\n\t\tvt res(SZ(a)+SZ(b)-1);\n\
    \t\tint n=1,cut=int(sqrt(mod));\n\t\twhile(n<SZ(res))n*=2;\n\t\tvc L(n),R(n),o1(n),o2(n);\
    \ // a = a1*cut + a2\n\t\tfor(int i=0;i<SZ(a);i++)\n\t\t\tL[i]=cd(ll(a[i])/cut,ll(a[i])%cut);\n\
    \t\tfor(int i=0;i<SZ(b);i++)\n\t\t\tR[i]=cd(ll(b[i])/cut,ll(b[i])%cut);\n\t\t\
    fft(L),fft(R);\n\t\tfor(int i=0;i<n;i++){\n\t\t\tint j=-i&(n-1); // o1 = a1*b,\
    \ o2 = a2*b\n\t\t\to1[j]=(L[i]+conj(L[j]))*R[i]/(2.*n);\n\t\t\to2[j]=(L[i]-conj(L[j]))*R[i]/cd(0,2.*n);\n\
    \t\t}\n\t\tfft(o1),fft(o2);\n\t\tfor(int i=0;i<SZ(res);i++){\n\t\t\tll x=llround(real(o1[i])),z=llround(imag(o2[i]));\n\
    \t\t\tll y=llround(imag(o1[i]))+llround(real(o2[i]));\n\t\t\tres[i]=((x%mod*cut+y)%mod*cut+z)%mod;\n\
    \t\t}\n\t\treturn res;\n\t}\n\tvt operator()(const vt &a,const vt &b){\n\t\tif\
    \ constexpr(mod>0)return convMod(a,b);\n\t\telse return conv(a,b);\n\t}\n};\n\
    #line 4 \"verify/polynomials/fft/convolution_mod_1000000007.test.cpp\"\n\nint\
    \ main(){\n    cin.tie(nullptr)->sync_with_stdio(false);\n    int n,m;\n    cin\
    \ >> n >> m;\n    vector<ll> a(n),b(m);\n    for(auto &x:a)cin >> x;\n    for(auto\
    \ &x:b)cin >> x;\n    auto c=FFT<ll,1000000007>::convMod(a,b);\n    for(int i=0;i<n+m-1;i++)cout\
    \ << c[i] << \" \\n\"[i==n+m-2];\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/convolution_mod_1000000007\"\
    \n#include \"src/contest/template.hpp\"\n#include \"src/polynomials/fft.hpp\"\n\
    \nint main(){\n    cin.tie(nullptr)->sync_with_stdio(false);\n    int n,m;\n \
    \   cin >> n >> m;\n    vector<ll> a(n),b(m);\n    for(auto &x:a)cin >> x;\n \
    \   for(auto &x:b)cin >> x;\n    auto c=FFT<ll,1000000007>::convMod(a,b);\n  \
    \  for(int i=0;i<n+m-1;i++)cout << c[i] << \" \\n\"[i==n+m-2];\n}\n"
  dependsOn:
  - src/contest/template.hpp
  - src/polynomials/fft.hpp
  isVerificationFile: true
  path: verify/polynomials/fft/convolution_mod_1000000007.test.cpp
  requiredBy: []
  timestamp: '2026-12-09 00:06:27+07:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/polynomials/fft/convolution_mod_1000000007.test.cpp
layout: document
redirect_from:
- /verify/verify/polynomials/fft/convolution_mod_1000000007.test.cpp
- /verify/verify/polynomials/fft/convolution_mod_1000000007.test.cpp.html
title: verify/polynomials/fft/convolution_mod_1000000007.test.cpp
---
