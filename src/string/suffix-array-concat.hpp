#pragma once
#include "src/string/suffix-array.hpp"

/**
 * Author: Teetat T.
 * Date: 2026-12-08
 * Description: A substring $w$ of $s$ = SA rank range $[l,r]$ of
 * suffixes starting with $w$, and $|w|$ ($-1$: absent, identity
 * \{0,0,0\}). concat gives $xy$ by binary search inside $x$'s range;
 * it is associative, so a segment tree over $t$ with leaves
 * leaf(A,s,t[i]) gives the range of any $t[l,r)$.
 * Usage: SuffixArray<string> A(s); SR x=leaf(A,s,'a');
 * Time: $O(\log n)$ per concat.
 */

using SR = array<int,3>; // l,r,len
template<class S>
SR concat(const SuffixArray<S> &A,SR x,SR y){
	if(x[2]<0||y[2]<0)return {0,0,-1};
	if(!x[2])return y;
	if(!y[2])return x;
	auto f=[&](int v){ // first rank in x with rank(rest)>=v
		int lo=x[0],hi=x[1]+1;
		while(lo<hi){
			int m=(lo+hi)/2;
			A.isa[A.sa[m]+x[2]]<v?lo=m+1:hi=m;
		}
		return lo;
	};
	int l=f(y[0]),r=f(y[1]+1)-1;
	if(l>r)return {0,0,-1};
	return {l,r,x[2]+y[2]};
}
// range of the 1-char string c in s (s is what A was built on)
template<class S>
SR leaf(const SuffixArray<S> &A,const S &s,int c){
	auto f=[&](int v){
		return int(partition_point(A.sa.begin()+1,A.sa.end(),
			[&](int i){return s[i]<v;})-A.sa.begin());
	};
	int l=f(c),r=f(c+1)-1;
	return l>r?SR{0,0,-1}:SR{l,r,1};
}
