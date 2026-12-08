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
  bundledCode: "#line 2 \"src/miscellaneous/todd-coxeter.hpp\"\n\n/**\n * Author:\
    \ Teetat T.\n * Date: 2026-12-09\n * Description: Todd-Coxeter: enumerates the\
    \ monoid with $k$\n * generators and relations $l_i=r_i$ (group relator $w=1$:\n\
    \ * $r=\\{\\}$). Returns the Cayley graph g[x][c] $= x \\cdot c$,\n * 0 = identity.\
    \ Terminates only if the result is finite.\n * Usage: // <A,B | AA=1, BBB=1, s=1>,\
    \ element of word t:\n * auto g=todd_coxeter(2,{{{0,0},{}},{{1,1,1},{}},{s,{}}});\n\
    \ * int x=0; for(int c:t)x=g[x][c];\n * Time: about $O(N k \\sum(|l_i|+|r_i|))$,\
    \ $N$ = nodes made.\n */\n\nusing vi=vector<int>;\nvector<vi> todd_coxeter(int\
    \ k,const vector<pair<vi,vi>> &rel){\n\tvi p; vector<vi> nx; vector<bool> vis;\n\
    \tauto f=[&](int u){while(p[u]!=u)u=p[u]=p[p[u]];return u;};\n\tauto node=[&]{\n\
    \t\tp.pb(SZ(p)),nx.pb(vi(k,-1)),vis.pb(0);\n\t\treturn SZ(p)-1;\n\t};\n\tauto\
    \ walk=[&](int u,const vi &w){\n\t\tfor(int c:w){\n\t\t\tu=f(u);\n\t\t\tif(nx[u][c]<0){int\
    \ v=node();nx[u][c]=v;}\n\t\t\tu=nx[u][c];\n\t\t}\n\t\treturn f(u);\n\t};\n\t\
    auto merge=[&](int a,int b){\n\t\tqueue<pair<int,int>> q;q.emplace(a,b);\n\t\t\
    while(SZ(q)){\n\t\t\tauto [u,v]=q.front();q.pop();\n\t\t\tu=f(u),v=f(v);\n\t\t\
    \tif(u==v)continue;\n\t\t\tif(u>v)swap(u,v); // keep 0 as identity\n\t\t\tp[v]=u,vis[u]=vis[u]||vis[v];\n\
    \t\t\tfor(int c=0;c<k;c++){\n\t\t\t\tint x=nx[u][c],y=nx[v][c];\n\t\t\t\tif(x<0)nx[u][c]=y;\n\
    \t\t\t\telse if(y>=0)q.emplace(x,y);\n\t\t\t}\n\t\t}\n\t};\n\tnode();\n\tfor(int\
    \ u=0;u<SZ(p);u++){\n\t\tint r=f(u);if(vis[r])continue;\n\t\tvis[r]=1;\n\t\tfor(int\
    \ c=0;c<k;c++)walk(r,{c});\n\t\tfor(auto &[l,s]:rel)merge(walk(r,l),walk(r,s));\n\
    \t}\n\tvi id(SZ(p),-1);int m=0;\n\tfor(int u=0;u<SZ(p);u++)if(f(u)==u)id[u]=m++;\n\
    \tvector<vi> g(m,vi(k));\n\tfor(int u=0;u<SZ(p);u++)if(id[u]>=0)\n\t\tfor(int\
    \ c=0;c<k;c++)g[id[u]][c]=id[f(nx[u][c])];\n\treturn g;\n}\n"
  code: "#pragma once\n\n/**\n * Author: Teetat T.\n * Date: 2026-12-09\n * Description:\
    \ Todd-Coxeter: enumerates the monoid with $k$\n * generators and relations $l_i=r_i$\
    \ (group relator $w=1$:\n * $r=\\{\\}$). Returns the Cayley graph g[x][c] $= x\
    \ \\cdot c$,\n * 0 = identity. Terminates only if the result is finite.\n * Usage:\
    \ // <A,B | AA=1, BBB=1, s=1>, element of word t:\n * auto g=todd_coxeter(2,{{{0,0},{}},{{1,1,1},{}},{s,{}}});\n\
    \ * int x=0; for(int c:t)x=g[x][c];\n * Time: about $O(N k \\sum(|l_i|+|r_i|))$,\
    \ $N$ = nodes made.\n */\n\nusing vi=vector<int>;\nvector<vi> todd_coxeter(int\
    \ k,const vector<pair<vi,vi>> &rel){\n\tvi p; vector<vi> nx; vector<bool> vis;\n\
    \tauto f=[&](int u){while(p[u]!=u)u=p[u]=p[p[u]];return u;};\n\tauto node=[&]{\n\
    \t\tp.pb(SZ(p)),nx.pb(vi(k,-1)),vis.pb(0);\n\t\treturn SZ(p)-1;\n\t};\n\tauto\
    \ walk=[&](int u,const vi &w){\n\t\tfor(int c:w){\n\t\t\tu=f(u);\n\t\t\tif(nx[u][c]<0){int\
    \ v=node();nx[u][c]=v;}\n\t\t\tu=nx[u][c];\n\t\t}\n\t\treturn f(u);\n\t};\n\t\
    auto merge=[&](int a,int b){\n\t\tqueue<pair<int,int>> q;q.emplace(a,b);\n\t\t\
    while(SZ(q)){\n\t\t\tauto [u,v]=q.front();q.pop();\n\t\t\tu=f(u),v=f(v);\n\t\t\
    \tif(u==v)continue;\n\t\t\tif(u>v)swap(u,v); // keep 0 as identity\n\t\t\tp[v]=u,vis[u]=vis[u]||vis[v];\n\
    \t\t\tfor(int c=0;c<k;c++){\n\t\t\t\tint x=nx[u][c],y=nx[v][c];\n\t\t\t\tif(x<0)nx[u][c]=y;\n\
    \t\t\t\telse if(y>=0)q.emplace(x,y);\n\t\t\t}\n\t\t}\n\t};\n\tnode();\n\tfor(int\
    \ u=0;u<SZ(p);u++){\n\t\tint r=f(u);if(vis[r])continue;\n\t\tvis[r]=1;\n\t\tfor(int\
    \ c=0;c<k;c++)walk(r,{c});\n\t\tfor(auto &[l,s]:rel)merge(walk(r,l),walk(r,s));\n\
    \t}\n\tvi id(SZ(p),-1);int m=0;\n\tfor(int u=0;u<SZ(p);u++)if(f(u)==u)id[u]=m++;\n\
    \tvector<vi> g(m,vi(k));\n\tfor(int u=0;u<SZ(p);u++)if(id[u]>=0)\n\t\tfor(int\
    \ c=0;c<k;c++)g[id[u]][c]=id[f(nx[u][c])];\n\treturn g;\n}\n"
  dependsOn: []
  isVerificationFile: false
  path: src/miscellaneous/todd-coxeter.hpp
  requiredBy: []
  timestamp: '2026-12-09 00:47:50+07:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: src/miscellaneous/todd-coxeter.hpp
layout: document
redirect_from:
- /library/src/miscellaneous/todd-coxeter.hpp
- /library/src/miscellaneous/todd-coxeter.hpp.html
title: src/miscellaneous/todd-coxeter.hpp
---
