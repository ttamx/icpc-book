#pragma once

/**
 * Author: Teetat T.
 * Date: 2026-12-09
 * Description: Todd-Coxeter: enumerates the monoid with $k$
 * generators and relations $l_i=r_i$ (group relator $w=1$:
 * $r=\{\}$). Returns the Cayley graph g[x][c] $= x \cdot c$,
 * 0 = identity. Terminates only if the result is finite.
 * Usage: // <A,B | AA=1, BBB=1, s=1>, element of word t:
 * auto g=todd_coxeter(2,{{{0,0},{}},{{1,1,1},{}},{s,{}}});
 * int x=0; for(int c:t)x=g[x][c];
 * Time: about $O(N k \sum(|l_i|+|r_i|))$, $N$ = nodes made.
 */

using vi=vector<int>;
vector<vi> todd_coxeter(int k,const vector<pair<vi,vi>> &rel){
	vi p; vector<vi> nx; vector<bool> vis;
	auto f=[&](int u){while(p[u]!=u)u=p[u]=p[p[u]];return u;};
	auto node=[&]{
		p.pb(SZ(p)),nx.pb(vi(k,-1)),vis.pb(0);
		return SZ(p)-1;
	};
	auto walk=[&](int u,const vi &w){
		for(int c:w){
			u=f(u);
			if(nx[u][c]<0){int v=node();nx[u][c]=v;}
			u=nx[u][c];
		}
		return f(u);
	};
	auto merge=[&](int a,int b){
		queue<pair<int,int>> q;q.emplace(a,b);
		while(SZ(q)){
			auto [u,v]=q.front();q.pop();
			u=f(u),v=f(v);
			if(u==v)continue;
			if(u>v)swap(u,v); // keep 0 as identity
			p[v]=u,vis[u]=vis[u]||vis[v];
			for(int c=0;c<k;c++){
				int x=nx[u][c],y=nx[v][c];
				if(x<0)nx[u][c]=y;
				else if(y>=0)q.emplace(x,y);
			}
		}
	};
	node();
	for(int u=0;u<SZ(p);u++){
		int r=f(u);if(vis[r])continue;
		vis[r]=1;
		for(int c=0;c<k;c++)walk(r,{c});
		for(auto &[l,s]:rel)merge(walk(r,l),walk(r,s));
	}
	vi id(SZ(p),-1);int m=0;
	for(int u=0;u<SZ(p);u++)if(f(u)==u)id[u]=m++;
	vector<vi> g(m,vi(k));
	for(int u=0;u<SZ(p);u++)if(id[u]>=0)
		for(int c=0;c<k;c++)g[id[u]][c]=id[f(nx[u][c])];
	return g;
}
