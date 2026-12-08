#pragma once

/**
 * Author: Teetat T.
 * Date: 2026-12-08
 * Description: Wavelet matrix, $0 \le a_i < 2^{lg}$. kth(l,r,k):
 * $k$-th smallest (0-indexed) in $a[l,r)$ and the sum of the $k$
 * smallest. count(l,r,x): \# and sum of values $< x$ in $a[l,r)$,
 * $0 \le x < 2^{lg}$; rectangle = count(y2)-count(y1).
 * Time: $O(N \cdot lg)$ build, $O(lg)$ query.
 * Status: stress-tested
 */

struct WaveletMatrix{
	int n,lg;
	vector<int> nz;
	vector<vector<int>> z;
	vector<vector<ll>> s;
	WaveletMatrix(vector<int> a,int lg=30):n(SZ(a)),lg(lg),
		nz(lg),z(lg,vector<int>(n+1)),s(lg,vector<ll>(n+1)){
		for(int b=lg-1;b>=0;b--){
			vector<int> L,R;
			for(int i=0;i<n;i++){
				z[b][i+1]=z[b][i]+!(a[i]>>b&1);
				(a[i]>>b&1?R:L).pb(a[i]);
			}
			nz[b]=SZ(L),a=L,a.insert(a.end(),ALL(R));
			for(int i=0;i<n;i++)s[b][i+1]=s[b][i]+a[i];
		}
	}
	pair<int,ll> kth(int l,int r,int k){
		int res=0;ll sum=0;
		for(int b=lg-1;b>=0;b--){
			int zl=z[b][l],zr=z[b][r];
			if(k<zr-zl)l=zl,r=zr;
			else{
				sum+=s[b][zr]-s[b][zl],k-=zr-zl,res|=1<<b;
				l+=nz[b]-zl,r+=nz[b]-zr;
			}
		}
		return {res,sum+(ll)res*k};
	}
	pair<int,ll> count(int l,int r,int x){ // values < x
		int c=0;ll sum=0;
		for(int b=lg-1;b>=0;b--){
			int zl=z[b][l],zr=z[b][r];
			if(x>>b&1)c+=zr-zl,sum+=s[b][zr]-s[b][zl],
				l+=nz[b]-zl,r+=nz[b]-zr;
			else l=zl,r=zr;
		}
		return {c,sum};
	}
};
