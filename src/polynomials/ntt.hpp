#pragma once
#include "src/number-theory/binpow.hpp"
#include "src/number-theory/modint.hpp"

/**
 * Author: Teetat T.
 * Description: NTT. ntt: DIF, natural in, bit-reversed out. intt:
 * DIT, bit-reversed in, natural out, $/n$. In bit-reversed order
 * $x \to -x$ is i\^{}1 and the first half is the half-size ntt.
 * Time: $O(N \log N)$
 */

// For p < 2^30 there is also e.g. 5 << 25, 7 << 26, 479 << 21
// and 483 << 21 (same root = 62). The last two are > 10^9.

template<class mint>
struct NTT{
	using vm = vector<mint>;
	static constexpr mint g=mint::get_root();
	static_assert(g!=0);
	static inline vm rt{0,1}; // rt[k+j] = w_{2k}^j
	static void prep(int n){
		for(int k=SZ(rt);k<n;k*=2){
			rt.resize(2*k);
			mint z[]={1,binpow(g,(mint::get_mod()-1)/(2*k))};
			for(int i=k;i<2*k;i++)rt[i]=rt[i/2]*z[i&1];
		}
	}
	static void ntt(vm &a){
		int n=SZ(a);prep(n);
		for(int k=n/2;k;k/=2)for(int i=0;i<n;i+=2*k)
			for(int j=0;j<k;j++){
				mint &x=a[i+j],&y=a[i+j+k],z=x-y;
				x+=y,y=z*rt[j+k];
			}
	}
	// intt: copy ntt, flip the k loop to k=1;k<n;k*=2 and
	// use the butterfly z=y*rt[j+k],y=x-z,x+=z; then the
	// reverse + scale lines below.
	static void intt(vm &a){
		int n=SZ(a);prep(n);
		for(int k=1;k<n;k*=2)for(int i=0;i<n;i+=2*k)
			for(int j=0;j<k;j++){
				mint &x=a[i+j],&y=a[i+j+k],z=y*rt[j+k];
				y=x-z,x+=z;
			}
		reverse(a.begin()+1,a.end());
		mint iv=mint(n).inv();
		for(auto &x:a)x*=iv;
	}
	// Natural order (normal ntt): after ntt(a), swap a[i] with
	// a[rev[i]] where rev[i]=(rev[i/2]|(i&1)<<L)/2, L=log2(n).
	// Same swap before intt if the input is in natural order.
	static vm conv(vm a,vm b){
		if(a.empty()||b.empty())return {};
		int s=SZ(a)+SZ(b)-1,n=1;
		while(n<s)n*=2;
		a.resize(n),b.resize(n),ntt(a),ntt(b);
		for(int i=0;i<n;i++)a[i]*=b[i];
		intt(a),a.resize(s);
		return a;
	}
	vm operator()(const vm &a,const vm &b){return conv(a,b);}
};
