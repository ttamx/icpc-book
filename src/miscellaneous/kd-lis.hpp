#pragma once

/**
 * Author: Teetat T.
 * Date: 2026-12-08
 * Description: dp[i] = longest chain ending at $i$, $j$ before $i$
 * iff $p_j < p_i$ in every coordinate. D[t] = points dominated by the
 * $t$-th (lexicographic order); dp = 1 + max level met by D[t],
 * binary searched (meeting level $v$ implies all lower, by
 * transitivity); levels reuse slots D[0..t). Needs $n \le N$.
 * Usage: auto dp=kd_lis<1<<15>(pts); // pts[i] = coordinates
 * Time: $O((k+\log n) n^2/64)$
 * Status: stress-tested
 */

template<int N>
vector<int> kd_lis(const vector<vector<int>> &p){
	int n=SZ(p),k=n?SZ(p[0]):0,L=0;
	vector<int> o(n),q(n),res(n);
	iota(ALL(o),0);
	sort(ALL(o),[&](int i,int j){return p[i]<p[j];});
	vector<bitset<N>> D(n);
	for(auto &b:D)b.set();
	for(int d=0;d<k;d++){
		auto c=[&](int t){return p[o[t]][d];};
		auto at=[&](int t){return c(q[t]);};
		iota(ALL(q),0);
		sort(ALL(q),[&](int a,int b){return c(a)<c(b);});
		bitset<N> cur;
		for(int i=0,j=0;i<n;i=j){
			for(;j<n&&at(j)==at(i);j++)D[q[j]]&=cur;
			for(int t=i;t<j;t++)cur[q[t]]=1;
		}
	}
	for(int t=0;t<n;t++){
		int lo=0,hi=L; // largest m with D[t] & T[m-1] != 0
		while(lo<hi){
			int m=(lo+hi+1)/2;
			(D[t]&D[m-1]).any()?lo=m:hi=m-1;
		}
		res[o[t]]=lo+1;
		if(L==lo)D[L++].reset(); // new level, free slot
		D[lo][t]=1;
	}
	return res;
}
