#pragma once

/**
 * Author: Teetat T.
 * Date: 2026-12-08
 * Description: Polynomial hash mod $2^{61}-1$. get(l,r) hashes
 * $s[l,r)$. Values of $s$ must be in $[0, 2^{61}-1)$. Use a random
 * base, the same one for strings you compare.
 * Usage: random_device rd; default_random_engine e(rd());
 * u64 b=uniform_int_distribution<u64>(1,(1LL<<61)-2)(e);
 * RollingHash ha(a,b),hb(t,b); ha.get(l,r)==hb.get(l2,r2)
 * Time: $O(N)$ build, $O(1)$ query.
 */

struct RollingHash{
	static constexpr u64 M=(1ULL<<61)-1;
	static u64 mul(u64 a,u64 b){
		auto x=(unsigned __int128)a*b;
		x=(x>>61)+(x&M);
		return x>=M?x-M:x;
	}
	vector<u64> h,p;
	template<class S>
	RollingHash(const S &s,u64 b):h(SZ(s)+1),p(SZ(s)+1,1){
		for(int i=0;i<SZ(s);i++){
			p[i+1]=mul(p[i],b);
			h[i+1]=mul(h[i],b)+s[i];
			if(h[i+1]>=M)h[i+1]-=M;
		}
	}
	u64 get(int l,int r){
		u64 x=h[r]+M-mul(h[l],p[r-l]);
		return x>=M?x-M:x;
	}
};
