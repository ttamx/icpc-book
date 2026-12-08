#pragma once
#include "src/polynomials/formal-power-series.hpp"

/**
 * Author: Teetat T.
 * Date: 2026-12-08
 * Description: $S_k=\sum_{i=1}^{n} i^k$ for all $k \le K$, any $n$.
 * $\sum_k S_k \frac{x^k}{k!}=\frac{e^x-e^{(n+1)x}}{x} \Big/
 * \frac{1-e^x}{x}$. One $k$: $S_k(n)$ has degree $k+1$, so
 * lagrange\_interpolate on $S_k(0..k+1)$. Needs $K+1 <$ mod.
 * Time: $O(K \log K)$
 */

template<class mint>
vector<mint> sum_of_powers(mint n,int K){
	vector<mint> f(K+2,1),g(K+2);
	for(int i=1;i<=K+1;i++)f[i]=f[i-1]*i;
	g[K+1]=f[K+1].inv();
	for(int i=K+1;i>0;i--)g[i-1]=g[i]*i;
	FormalPowerSeries<mint> a(K+1),b(K+1);
	mint p=n+1; // p = (n+1)^{k+1}
	for(int k=0;k<=K;k++,p*=n+1)a[k]=(p-1)*g[k+1],b[k]=g[k+1];
	a=(a*b.inv()).pre(K+1);
	for(int k=0;k<=K;k++)a[k]*=f[k];
	return a;
}
