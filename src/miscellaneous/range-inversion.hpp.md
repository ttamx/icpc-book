---
data:
  _extendedDependsOn: []
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/miscellaneous/range-inversion/static_range_inversions_query.test.cpp
    title: verify/miscellaneous/range-inversion/static_range_inversions_query.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 2 \"src/miscellaneous/range-inversion.hpp\"\n\n/**\n * Author:\
    \ Teetat T.\n * Date: 2026-12-08\n * Description: Online range inversion count,\
    \ query(l,r) over\n * $a[l,r)$, any values. $\\sqrt n$ blocks: in-block pre/suf,\n\
    \ * cnt[t][j] = prefix pairs (position, block $t$), dp over blocks.\n * Time:\
    \ build $O(N\\sqrt N)$ (and memory), query $O(\\sqrt N)$\n * Status: stress-tested\n\
    \ */\n\nstruct RangeInversion{\n\tint n,B,k;\n\tvector<int> p,o; // o: positions\
    \ of each block sorted by p\n\tvector<ll> pre,suf;\n\tvector<vector<int>> cnt;\n\
    \tvector<vector<ll>> dp;\n\tRangeInversion(const vector<int> &a):n(SZ(a)),\n\t\
    \tB(max(1,(int)sqrt(n))),k((n+B-1)/B),p(n),o(n),pre(n),\n\t\tsuf(n),cnt(k,vector<int>(n+1)),dp(k+1,vector<ll>(k+1)){\n\
    \t\tiota(ALL(o),0);\n\t\tsort(ALL(o),[&](int i,int j){\n\t\t\treturn pair(a[i],i)<pair(a[j],j);});\n\
    \t\tfor(int i=0;i<n;i++)p[o[i]]=i;\n\t\tiota(ALL(o),0);\n\t\tfor(int t=0;t<k;t++){\n\
    \t\t\tint L=t*B,R=min(n,L+B);\n\t\t\tll s=0;\n\t\t\tfor(int j=L;j<R;j++){\n\t\t\
    \t\tfor(int i=L;i<j;i++)s+=p[i]>p[j];\n\t\t\t\tpre[j]=s;\n\t\t\t}\n\t\t\ts=0;\n\
    \t\t\tfor(int j=R-1;j>=L;j--){\n\t\t\t\tfor(int i=j+1;i<R;i++)s+=p[j]>p[i];\n\t\
    \t\t\tsuf[j]=s;\n\t\t\t}\n\t\t\tsort(o.begin()+L,o.begin()+R,[&](int i,int j){\n\
    \t\t\t\treturn p[i]<p[j];});\n\t\t\tvector<int> c(n+1); // c[v] = #block values\
    \ < v\n\t\t\tfor(int j=L;j<R;j++)c[p[j]+1]=1;\n\t\t\tpartial_sum(ALL(c),c.begin());\n\
    \t\t\tfor(int j=0;j<n;j++)cnt[t][j+1]=cnt[t][j]+\n\t\t\t\t(j<L?c[p[j]]:j>=R?R-L-c[p[j]+1]:0);\n\
    \t\t}\n\t\tfor(int i=k-1;i>=0;i--){\n\t\t\tint L=i*B,R=min(n,L+B);\n\t\t\tdp[i][i]=pre[R-1];\n\
    \t\t\tfor(int j=i+1;j<k;j++)\n\t\t\t\tdp[i][j]=dp[i+1][j]+dp[i][j-1]-dp[i+1][j-1]\n\
    \t\t\t\t\t+cnt[j][R]-cnt[j][L];\n\t\t}\n\t}\n\tll merge(vector<int> &x,vector<int>\
    \ &y){ // #(x>y)\n\t\tll res=0;\n\t\tfor(int i=0,j=0;i<SZ(x);res+=j,i++)\n\t\t\
    \twhile(j<SZ(y)&&y[j]<x[i])j++;\n\t\treturn res;\n\t}\n\tll query(int l,int r){\n\
    \t\tif(l>=r)return 0;\n\t\tint bl=l/B,br=(r-1)/B,L=bl*B,R=min(n,L+B),M=br*B;\n\
    \t\tvector<int> x,y;\n\t\tif(bl==br){\n\t\t\tfor(int i=L;i<R;i++){\n\t\t\t\tint\
    \ j=o[i];\n\t\t\t\tif(j<l)x.pb(p[j]);\n\t\t\t\telse if(j<r)y.pb(p[j]);\n\t\t\t\
    }\n\t\t\treturn pre[r-1]-(l>L?pre[l-1]:0)-merge(x,y);\n\t\t}\n\t\tll res=suf[l]+pre[r-1]+dp[bl+1][br-1];\n\
    \t\tfor(int t=bl+1;t<br;t++)\n\t\t\tres+=cnt[t][R]-cnt[t][l]+cnt[t][r]-cnt[t][M];\n\
    \t\tfor(int i=L;i<R;i++)if(o[i]>=l)x.pb(p[o[i]]);\n\t\tfor(int i=M;i<min(n,M+B);i++)if(o[i]<r)y.pb(p[o[i]]);\n\
    \t\treturn res+merge(x,y);\n\t}\n};\n"
  code: "#pragma once\n\n/**\n * Author: Teetat T.\n * Date: 2026-12-08\n * Description:\
    \ Online range inversion count, query(l,r) over\n * $a[l,r)$, any values. $\\\
    sqrt n$ blocks: in-block pre/suf,\n * cnt[t][j] = prefix pairs (position, block\
    \ $t$), dp over blocks.\n * Time: build $O(N\\sqrt N)$ (and memory), query $O(\\\
    sqrt N)$\n * Status: stress-tested\n */\n\nstruct RangeInversion{\n\tint n,B,k;\n\
    \tvector<int> p,o; // o: positions of each block sorted by p\n\tvector<ll> pre,suf;\n\
    \tvector<vector<int>> cnt;\n\tvector<vector<ll>> dp;\n\tRangeInversion(const vector<int>\
    \ &a):n(SZ(a)),\n\t\tB(max(1,(int)sqrt(n))),k((n+B-1)/B),p(n),o(n),pre(n),\n\t\
    \tsuf(n),cnt(k,vector<int>(n+1)),dp(k+1,vector<ll>(k+1)){\n\t\tiota(ALL(o),0);\n\
    \t\tsort(ALL(o),[&](int i,int j){\n\t\t\treturn pair(a[i],i)<pair(a[j],j);});\n\
    \t\tfor(int i=0;i<n;i++)p[o[i]]=i;\n\t\tiota(ALL(o),0);\n\t\tfor(int t=0;t<k;t++){\n\
    \t\t\tint L=t*B,R=min(n,L+B);\n\t\t\tll s=0;\n\t\t\tfor(int j=L;j<R;j++){\n\t\t\
    \t\tfor(int i=L;i<j;i++)s+=p[i]>p[j];\n\t\t\t\tpre[j]=s;\n\t\t\t}\n\t\t\ts=0;\n\
    \t\t\tfor(int j=R-1;j>=L;j--){\n\t\t\t\tfor(int i=j+1;i<R;i++)s+=p[j]>p[i];\n\t\
    \t\t\tsuf[j]=s;\n\t\t\t}\n\t\t\tsort(o.begin()+L,o.begin()+R,[&](int i,int j){\n\
    \t\t\t\treturn p[i]<p[j];});\n\t\t\tvector<int> c(n+1); // c[v] = #block values\
    \ < v\n\t\t\tfor(int j=L;j<R;j++)c[p[j]+1]=1;\n\t\t\tpartial_sum(ALL(c),c.begin());\n\
    \t\t\tfor(int j=0;j<n;j++)cnt[t][j+1]=cnt[t][j]+\n\t\t\t\t(j<L?c[p[j]]:j>=R?R-L-c[p[j]+1]:0);\n\
    \t\t}\n\t\tfor(int i=k-1;i>=0;i--){\n\t\t\tint L=i*B,R=min(n,L+B);\n\t\t\tdp[i][i]=pre[R-1];\n\
    \t\t\tfor(int j=i+1;j<k;j++)\n\t\t\t\tdp[i][j]=dp[i+1][j]+dp[i][j-1]-dp[i+1][j-1]\n\
    \t\t\t\t\t+cnt[j][R]-cnt[j][L];\n\t\t}\n\t}\n\tll merge(vector<int> &x,vector<int>\
    \ &y){ // #(x>y)\n\t\tll res=0;\n\t\tfor(int i=0,j=0;i<SZ(x);res+=j,i++)\n\t\t\
    \twhile(j<SZ(y)&&y[j]<x[i])j++;\n\t\treturn res;\n\t}\n\tll query(int l,int r){\n\
    \t\tif(l>=r)return 0;\n\t\tint bl=l/B,br=(r-1)/B,L=bl*B,R=min(n,L+B),M=br*B;\n\
    \t\tvector<int> x,y;\n\t\tif(bl==br){\n\t\t\tfor(int i=L;i<R;i++){\n\t\t\t\tint\
    \ j=o[i];\n\t\t\t\tif(j<l)x.pb(p[j]);\n\t\t\t\telse if(j<r)y.pb(p[j]);\n\t\t\t\
    }\n\t\t\treturn pre[r-1]-(l>L?pre[l-1]:0)-merge(x,y);\n\t\t}\n\t\tll res=suf[l]+pre[r-1]+dp[bl+1][br-1];\n\
    \t\tfor(int t=bl+1;t<br;t++)\n\t\t\tres+=cnt[t][R]-cnt[t][l]+cnt[t][r]-cnt[t][M];\n\
    \t\tfor(int i=L;i<R;i++)if(o[i]>=l)x.pb(p[o[i]]);\n\t\tfor(int i=M;i<min(n,M+B);i++)if(o[i]<r)y.pb(p[o[i]]);\n\
    \t\treturn res+merge(x,y);\n\t}\n};\n"
  dependsOn: []
  isVerificationFile: false
  path: src/miscellaneous/range-inversion.hpp
  requiredBy: []
  timestamp: '2026-12-09 00:06:27+07:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/miscellaneous/range-inversion/static_range_inversions_query.test.cpp
documentation_of: src/miscellaneous/range-inversion.hpp
layout: document
redirect_from:
- /library/src/miscellaneous/range-inversion.hpp
- /library/src/miscellaneous/range-inversion.hpp.html
title: src/miscellaneous/range-inversion.hpp
---
