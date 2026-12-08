#pragma once

/**
 * Author: Teetat T.
 * Date: 2026-10-26
 * Description: Min-cost assignment: given an n x m cost matrix
 * (n<=m), match every row to a distinct column. Returns
 * {cost, match} with match[i] = column of row i. Negate for max.
 * Time: O(N^2 M).
 */

template<class T>
pair<T,vector<int>> weighted_perfect_matching(
    const vector<vector<T>> &a){
    int n=SZ(a),m=n?SZ(a[0]):0,c,s,r;
    assert(n<=m);
    vector<T> dist(m),pot(m);
    vector<int> match(n),rev(m,-1),col(m),pre(m);
    T d=0,nd,cost=0;
    while(n--){
        for(int i=0;i<m;i++)dist[i]=a[n][i],col[i]=i,pre[i]=n;
        for(s=0;;){
            for(int i=s;i<m;i++){
                c=col[i];
                nd=dist[c]-pot[c];
                if(i==s||d>nd)d=nd,swap(col[s],col[i]);
            }
            if((r=rev[c=col[s++]])==-1)break;
            for(int i=0;i<m;i++)
                if(dist[i]>(nd=a[r][i]-a[r][c]+dist[c]))
                    dist[i]=nd,pre[i]=r;
        }
        cost+=dist[c];
        while(s--)pot[col[s]]=dist[col[s]]-d;
        for(;r!=n;swap(c,match[r]))r=rev[c]=pre[c];
    }
    return {cost,match};
}