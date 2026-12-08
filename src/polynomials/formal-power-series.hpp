#pragma once
#include "src/polynomials/ntt.hpp"
#include "src/number-theory/mod-sqrt.hpp"

/**
 * Author: Teetat T.
 * Date: 2024-03-17
 * Description: basic operations of formal power series
 */

template<class mint>
struct FormalPowerSeries:vector<mint>{
    using vector<mint>::vector;
    using FPS = FormalPowerSeries;

    FPS &operator+=(const FPS &r){
        if(r.size()>this->size())this->resize(r.size());
        for(int i=0;i<r.size();i++)(*this)[i]+=r[i];
        return *this;
    }
    FPS &operator+=(const mint &r){
        if(this->empty())this->resize(1);
        (*this)[0]+=r;
        return *this;
    }
    FPS &operator-=(const FPS &r){
        if(r.size()>this->size())this->resize(r.size());
        for(int i=0;i<r.size();i++)(*this)[i]-=r[i];
        return *this;
    }
    FPS &operator-=(const mint &r){
        if(this->empty())this->resize(1);
        (*this)[0]-=r;
        return *this;
    }
    FPS &operator*=(const FPS &r){
        auto res=NTT<mint>()(*this,r);
        return *this=FPS(res.begin(),res.end());
    }
    FPS &operator*=(const mint &r){
        for(auto &a:*this)a*=r;
        return *this;
    }
    FPS &operator/=(const FPS &r){ // r.back()!=0
        if(this->size()<r.size())return *this=FPS();
        int n=this->size()-r.size()+1;
        auto q=rev().pre(n)*r.rev().inv(n);
        return *this=q.pre(n).rev();
    }
    FPS &operator%=(const FPS &r){
        *this-=*this/r*r;
        return *this=pre(r.size()-1).shrink();
    }

    friend FPS operator+(FPS l,const FPS &r){return l+=r;}
    friend FPS operator+(FPS l,const mint &r){return l+=r;}
    friend FPS operator+(const mint &l,FPS r){return r+=l;}
    friend FPS operator-(FPS l,const FPS &r){return l-=r;}
    friend FPS operator-(FPS l,const mint &r){return l-=r;}
    friend FPS operator-(const mint &l,FPS r){return -(r-l);}
    friend FPS operator*(FPS l,const FPS &r){return l*=r;}
    friend FPS operator*(FPS l,const mint &r){return l*=r;}
    friend FPS operator*(const mint &l,FPS r){return r*=l;}
    friend FPS operator/(FPS l,const FPS &r){return l/=r;}
    friend FPS operator%(FPS l,const FPS &r){return l%=r;}

    FPS operator-()const{return (*this)*-1;}

    FPS rev()const{
        FPS res(*this);
        reverse(res.begin(),res.end());
        return res;
    }
    FPS pre(int sz)const{
        int k=min(int(this->size()),sz);
        FPS res(this->begin(),this->begin()+k);
        res.resize(sz);
        return res;
    }
    FPS shrink()const{
        FPS res(*this);
        while(!res.empty()&&res.back()==mint{})res.pop_back();
        return res;
    }
    FPS operator>>(int sz)const{
        if(this->size()<=sz)return {};
        FPS res(*this);
        res.erase(res.begin(),res.begin()+sz);
        return res;
    }
    FPS operator<<(int sz)const{
        FPS res(*this);
        res.insert(res.begin(),sz,mint{});
        return res;
    }
    FPS diff()const{
        const int n=this->size();
        FPS res(max(0,n-1));
        for(int i=1;i<n;i++)res[i-1]=(*this)[i]*mint(i);
        return res;
    }
    FPS integral()const{
        const int n=this->size();
        FPS res(n+1);
        res[0]=0;
        if(n>0)res[1]=1;
        ll mod=mint::get_mod();
        for(int i=2;i<=n;i++)res[i]=(-res[mod%i])*(mod/i);
        for(int i=0;i<n;i++)res[i+1]*=(*this)[i];
        return res;
    }
    mint eval(const mint &x)const{
        mint res=0,w=1;
        for(auto &a:*this)res+=a*w,w*=x;
        return res;
    }

    // Newton with NTT reuse: ntt of size 2m on f mod x^{2m},
    // wrap-around garbage only lands in the discarded half.
    FPS inv(int deg=-1)const{
        assert(!this->empty()&&(*this)[0]!=mint(0));
        if(deg==-1)deg=this->size();
        using N=NTT<mint>;
        FPS g{(*this)[0].inv()};
        for(int m=1;m<deg;m*=2){
            FPS f=pre(2*m),h=g;
            h.resize(2*m),N::ntt(f),N::ntt(h);
            for(int i=0;i<2*m;i++)f[i]*=h[i];
            N::intt(f),fill(f.begin(),f.begin()+m,0);
            N::ntt(f);
            for(int i=0;i<2*m;i++)f[i]*=-h[i];
            N::intt(f),g.insert(g.end(),f.begin()+m,f.end());
        }
        return g.pre(deg);
    }
    FPS log(int deg=-1)const{
        assert(!this->empty()&&(*this)[0]==mint(1));
        if(deg==-1)deg=this->size();
        auto d=pre(deg).diff()*inv(deg);
        return d.pre(deg-1).integral();
    }
    // f=exp(h) mod x^m, g=1/f mod x^{m/2}, G=ntt_m(g).
    // F[0,m) = ntt_m(f) since ntt output is bit-reversed.
    FPS exp(int deg=-1)const{
        assert(this->empty()||(*this)[0]==mint(0));
        if(deg==-1)deg=this->size();
        using N=NTT<mint>;
        FPS f{1,pre(2)[1]},g{1},G{1,1};
        for(int m=2;m<deg;m*=2){
            FPS F=f,z(m),x=pre(m).diff();
            F.resize(2*m),N::ntt(F);
            for(int i=0;i<m;i++)z[i]=F[i]*G[i]; // g: m/2 -> m
            N::intt(z),fill(z.begin(),z.begin()+m/2,0);
            N::ntt(z);
            for(int i=0;i<m;i++)z[i]*=-G[i];
            N::intt(z),g.insert(g.end(),z.begin()+m/2,z.end());
            G=g,G.resize(2*m),N::ntt(G);
            x.resize(m),N::ntt(x); // x = f*h' - f'
            for(int i=0;i<m;i++)x[i]*=F[i];
            N::intt(x),x-=f.diff(),x.resize(2*m);
            for(int i=0;i<m-1;i++)x[m+i]=x[i],x[i]=0;
            N::ntt(x); // x = h - int(h' + g*(f'-f*h'))
            for(int i=0;i<2*m;i++)x[i]*=G[i];
            N::intt(x),x.pop_back(),x=x.integral()+pre(2*m);
            fill(x.begin(),x.begin()+m,0),N::ntt(x);
            for(int i=0;i<2*m;i++)x[i]*=F[i];
            N::intt(x),f.insert(f.end(),x.begin()+m,x.end());
        }
        return f.pre(deg);
    }
    // {} if no sqrt. Q <- (Q + P/Q)/2 on P = f / x^i.
    FPS sqrt(int deg=-1)const{
        if(deg==-1)deg=this->size();
        int i=0;
        while(i<deg&&i<this->size()&&(*this)[i]==mint(0))i++;
        if(i>=deg)return FPS(deg);
        ll r=mod_sqrt((*this)[i].val(),mint::get_mod());
        if(i%2||r<0)return {};
        int d=deg-i/2;
        FPS p=(*this>>i).pre(d),q{mint(r)};
        mint h=mint(2).inv();
        for(int m=1;m<d;m*=2)
            q=(q+p.pre(2*m)*q.inv(2*m)).pre(2*m)*h;
        return q.pre(d)<<(i/2);
    }
    FPS pow(ll k,int deg=-1)const{
        const int n=this->size();
        if(deg==-1)deg=n;
        if(k==0){
            FPS res(deg);
            if(deg)res[0]=mint(1);
            return res;
        }
        for(int i=0;i<n;i++){
            if(__int128_t(i)*k>=deg)return FPS(deg,mint(0));
            if((*this)[i]==mint(0))continue;
            int d=deg-i*k; // only d terms survive the shift
            mint c=(*this)[i];
            FPS res=((*this>>i).pre(d)*c.inv()).log(d);
            return ((res*k).exp(d)*binpow(c,k))<<(i*k);
        }
        return FPS(deg,mint(0));
    }
};