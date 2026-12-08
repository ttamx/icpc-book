#pragma once

/**
 * Author: Teetat T.
 * Date: 2024-03-17
 * Description: FFT. conv: exact if values fit in double
 * ($N \log N \max|a| \max|b| < 9 \cdot 10^{14}$, more in practice).
 * convMod: any mod $< 2^{31}$, inputs in $[0, mod)$, $N \le 2^{20}$.
 * Roots are computed in long double once and cached.
 * Time: $O(N \log N)$
 */

template<class T=ll,int mod=0>
struct FFT{
	using vt = vector<T>;
	using cd = complex<double>;
	using vc = vector<cd>;
	static void fft(vc &a){
		int n=SZ(a),L=31-__builtin_clz(n);
		static vector<complex<db>> R(2,1);
		static vc rt(2,1);
		for(static int k=2;k<n;k*=2){
			R.resize(n),rt.resize(n);
			auto x=polar(db(1),PI/k);
			for(int i=k;i<2*k;i++)
				rt[i]=R[i]=i&1?R[i/2]*x:R[i/2];
		}
		vector<int> rev(n);
		for(int i=0;i<n;i++)rev[i]=(rev[i/2]|(i&1)<<L)/2;
		for(int i=0;i<n;i++)if(i<rev[i])swap(a[i],a[rev[i]]);
		for(int k=1;k<n;k*=2)for(int i=0;i<n;i+=2*k)
			for(int j=0;j<k;j++){ // z=rt[j+k]*a[i+j+k]
				auto x=(double*)&rt[j+k],y=(double*)&a[i+j+k];
				cd z(x[0]*y[0]-x[1]*y[1],x[0]*y[1]+x[1]*y[0]);
				a[i+j+k]=a[i+j]-z,a[i+j]+=z;
			}
	}
	static vt conv(const vt &a,const vt &b){
		if(a.empty()||b.empty())return {};
		vt res(SZ(a)+SZ(b)-1);
		int n=1;
		while(n<SZ(res))n*=2;
		vc in(n),out(n);
		copy(ALL(a),in.begin());
		for(int i=0;i<SZ(b);i++)in[i].imag(b[i]);
		fft(in);
		for(auto &x:in)x*=x;
		for(int i=0;i<n;i++)out[i]=in[-i&(n-1)]-conj(in[i]);
		fft(out);
		for(int i=0;i<SZ(res);i++){
			double x=imag(out[i])/(4*n);
			res[i]=is_integral_v<T>?T(llround(x)):T(x);
		}
		return res;
	}
	static vt convMod(const vt &a,const vt &b){
		static_assert(mod>0);
		if(a.empty()||b.empty())return {};
		vt res(SZ(a)+SZ(b)-1);
		int n=1,cut=int(sqrt(mod));
		while(n<SZ(res))n*=2;
		vc L(n),R(n),o1(n),o2(n); // a = a1*cut + a2
		for(int i=0;i<SZ(a);i++)
			L[i]=cd(ll(a[i])/cut,ll(a[i])%cut);
		for(int i=0;i<SZ(b);i++)
			R[i]=cd(ll(b[i])/cut,ll(b[i])%cut);
		fft(L),fft(R);
		for(int i=0;i<n;i++){
			int j=-i&(n-1); // o1 = a1*b, o2 = a2*b
			o1[j]=(L[i]+conj(L[j]))*R[i]/(2.*n);
			o2[j]=(L[i]-conj(L[j]))*R[i]/cd(0,2.*n);
		}
		fft(o1),fft(o2);
		for(int i=0;i<SZ(res);i++){
			ll x=llround(real(o1[i])),z=llround(imag(o2[i]));
			ll y=llround(imag(o1[i]))+llround(real(o2[i]));
			res[i]=((x%mod*cut+y)%mod*cut+z)%mod;
		}
		return res;
	}
	vt operator()(const vt &a,const vt &b){
		if constexpr(mod>0)return convMod(a,b);
		else return conv(a,b);
	}
};
