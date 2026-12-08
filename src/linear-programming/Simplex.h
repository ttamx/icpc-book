/**
 * Author: Stanford
 * Source: Stanford Notebook
 * License: MIT
 * Description: Max $c^T x$ s.t.\ $Ax \le b$, $x \ge 0$. Returns
 * -inf if infeasible, inf if unbounded; $x$ = an optimum.
 * Usage:
 * vvd A = {{1,-1}, {-1,1}, {-1,-2}};
 * vd b = {1,1,-4}, c = {-1,-1}, x;
 * T val = LPSolver(A, b, c).solve(x);
 * Time: O(NM * \#pivots), $O(2^n)$ worst case.
 * Status: seems to work?
 */
#pragma once

using T = double; // long double, Rational, double + mod<P>...
using vd = vector<T>;
using vvd = vector<vd>;
const T eps=1e-8,inf=1/.0;
#define ltj(X) if(s==-1||pair(X[j],N[j])<pair(X[s],N[s]))s=j

struct LPSolver{
	int m,n;vector<int> N,B;vvd D;
	LPSolver(const vvd &A,const vd &b,const vd &c)
		:m(SZ(b)),n(SZ(c)),N(n+1),B(m),D(m+2,vd(n+2)){
		for(int i=0;i<m;i++)copy(ALL(A[i]),D[i].begin()),
			B[i]=n+i,D[i][n]=-1,D[i][n+1]=b[i];
		for(int j=0;j<n;j++)N[j]=j,D[m][j]=-c[j];
		N[n]=-1,D[m+1][n]=1;
	}
	void pivot(int r,int s){
		T *a=D[r].data(),inv=1/a[s];
		for(int i=0;i<m+2;i++)if(i!=r&&abs(D[i][s])>eps){
			T *b=D[i].data(),inv2=b[s]*inv;
			for(int j=0;j<n+2;j++)b[j]-=a[j]*inv2;
			b[s]=a[s]*inv2;
		}
		for(int j=0;j<n+2;j++)if(j!=s)D[r][j]*=inv;
		for(int i=0;i<m+2;i++)if(i!=r)D[i][s]*=-inv;
		D[r][s]=inv,swap(B[r],N[s]);
	}
	bool simplex(int phase){
		for(int x=m+phase-1;;){
			int s=-1,r=-1;
			for(int j=0;j<=n;j++)if(N[j]!=-phase)ltj(D[x]);
			if(D[x][s]>=-eps)return true;
			auto q=[&](int i){
				return pair(D[i][n+1]/D[i][s],B[i]);};
			for(int i=0;i<m;i++)
				if(D[i][s]>eps&&(r==-1||q(i)<q(r)))r=i;
			if(r==-1)return false;
			pivot(r,s);
		}
	}
	T solve(vd &x){
		int r=0;
		for(int i=1;i<m;i++)if(D[i][n+1]<D[r][n+1])r=i;
		if(D[r][n+1]<-eps){
			pivot(r,n);
			if(!simplex(2)||D[m+1][n+1]<-eps)return -inf;
			for(int i=0;i<m;i++)if(B[i]==-1){
				int s=0;
				for(int j=1;j<=n;j++)ltj(D[i]);
				pivot(i,s);
			}
		}
		bool ok=simplex(1);x=vd(n);
		for(int i=0;i<m;i++)if(B[i]<n)x[B[i]]=D[i][n+1];
		return ok?D[m][n+1]:inf;
	}
};
