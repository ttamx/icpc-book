#pragma once

/**
 * Author: Teetat T.
 * Date: 2026-12-08
 * Description: Online range inversion count, query(l,r) over
 * $a[l,r)$, any values. $\sqrt n$ blocks: in-block pre/suf,
 * cnt[t][j] = prefix pairs (position, block $t$), dp over blocks.
 * Time: build $O(N\sqrt N)$ (and memory), query $O(\sqrt N)$
 * Status: stress-tested
 */

struct RangeInversion{
	int n,B,k;
	vector<int> p,o; // o: positions of each block sorted by p
	vector<ll> pre,suf;
	vector<vector<int>> cnt;
	vector<vector<ll>> dp;
	RangeInversion(const vector<int> &a):n(SZ(a)),
		B(max(1,(int)sqrt(n))),k((n+B-1)/B),p(n),o(n),pre(n),
		suf(n),cnt(k,vector<int>(n+1)),dp(k+1,vector<ll>(k+1)){
		iota(ALL(o),0);
		sort(ALL(o),[&](int i,int j){
			return pair(a[i],i)<pair(a[j],j);});
		for(int i=0;i<n;i++)p[o[i]]=i;
		iota(ALL(o),0);
		for(int t=0;t<k;t++){
			int L=t*B,R=min(n,L+B);
			ll s=0;
			for(int j=L;j<R;j++){
				for(int i=L;i<j;i++)s+=p[i]>p[j];
				pre[j]=s;
			}
			s=0;
			for(int j=R-1;j>=L;j--){
				for(int i=j+1;i<R;i++)s+=p[j]>p[i];
				suf[j]=s;
			}
			sort(o.begin()+L,o.begin()+R,[&](int i,int j){
				return p[i]<p[j];});
			vector<int> c(n+1); // c[v] = #block values < v
			for(int j=L;j<R;j++)c[p[j]+1]=1;
			partial_sum(ALL(c),c.begin());
			for(int j=0;j<n;j++)cnt[t][j+1]=cnt[t][j]+
				(j<L?c[p[j]]:j>=R?R-L-c[p[j]+1]:0);
		}
		for(int i=k-1;i>=0;i--){
			int L=i*B,R=min(n,L+B);
			dp[i][i]=pre[R-1];
			for(int j=i+1;j<k;j++)
				dp[i][j]=dp[i+1][j]+dp[i][j-1]-dp[i+1][j-1]
					+cnt[j][R]-cnt[j][L];
		}
	}
	ll merge(vector<int> &x,vector<int> &y){ // #(x>y)
		ll res=0;
		for(int i=0,j=0;i<SZ(x);res+=j,i++)
			while(j<SZ(y)&&y[j]<x[i])j++;
		return res;
	}
	ll query(int l,int r){
		if(l>=r)return 0;
		int bl=l/B,br=(r-1)/B,L=bl*B,R=min(n,L+B),M=br*B;
		vector<int> x,y;
		if(bl==br){
			for(int i=L;i<R;i++){
				int j=o[i];
				if(j<l)x.pb(p[j]);
				else if(j<r)y.pb(p[j]);
			}
			return pre[r-1]-(l>L?pre[l-1]:0)-merge(x,y);
		}
		ll res=suf[l]+pre[r-1]+dp[bl+1][br-1];
		for(int t=bl+1;t<br;t++)
			res+=cnt[t][R]-cnt[t][l]+cnt[t][r]-cnt[t][M];
		for(int i=L;i<R;i++)if(o[i]>=l)x.pb(p[o[i]]);
		for(int i=M;i<min(n,M+B);i++)if(o[i]<r)y.pb(p[o[i]]);
		return res+merge(x,y);
	}
};
