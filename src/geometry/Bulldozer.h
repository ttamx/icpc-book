/**
 * Author: Teetat T.
 * Date: 2026-12-08
 * License: CC0
 * Description: Rotating sweep line. Sorts $a$, visits pairs $i>j$ in
 * ccw order of $d=a_i-a_j$; then $|pos_i-pos_j|=1$, earlier ord is
 * right of $a_j \to a_i$, later is left. f runs before the swap.
 * Distinct points; collinear OK.
 * Usage: bulldozer(a,f) with f(int i,int j,vi ord,vi pos) by ref.
 * Time: O(n^2 \log n)
 * Status: stress-tested
 */
#pragma once
#include "src/geometry/Point.h"

using P = Point<ll>;

template<class F>
void bulldozer(vector<P> &a,F f){
	int n=SZ(a);
	sort(ALL(a));
	vector<int> ord(n),pos(n);
	iota(ALL(ord),0),iota(ALL(pos),0);
	vector<pair<int,int>> v;
	for(int i=0;i<n;i++)for(int j=0;j<i;j++)v.eb(i,j);
	auto d=[&](auto x){return a[x.first]-a[x.second];};
	sort(ALL(v),[&](auto x,auto y){
		ll c=d(x).cross(d(y));
		return c?c>0:x<y;
	});
	for(auto [i,j]:v){
		f(i,j,ord,pos);
		swap(ord[pos[i]],ord[pos[j]]),swap(pos[i],pos[j]);
	}
}
