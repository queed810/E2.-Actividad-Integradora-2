#ifndef DSU_MST_H
#define DSU_MST_H

#include <vector>
#include <algorithm>
#include "util.h"

struct DSU {
    int n;
    std::vector<int> p, r;
    DSU(int n_=0): n(n_), p(n_), r(n_,0) { for(int i=0;i<n;i++) p[i]=i; }
    int find(int x){ return p[x]==x? x : p[x]=find(p[x]); }
    bool unite(int a,int b){ a=find(a); b=find(b); if(a==b) return false; if(r[a]<r[b]) std::swap(a,b); p[b]=a; if(r[a]==r[b]) r[a]++; return true; }
};

struct Edge { int u; int v; double w; };

inline std::vector<std::pair<int,int>> computeMST(int N, const std::vector<std::vector<double>>& dist) {
    std::vector<Edge> edges;
    for(int i=0;i<N;i++) for(int j=i+1;j<N;j++) if(dist[i][j] > 0.0) edges.push_back({i,j,dist[i][j]});
    std::sort(edges.begin(), edges.end(), [](const Edge &a, const Edge &b){ return a.w < b.w; });
    DSU dsu(N);
    std::vector<std::pair<int,int>> res;
    for(const auto &e : edges){
        if(dsu.unite(e.u, e.v)){
            res.emplace_back(e.u, e.v);
            if((int)res.size() == N-1) break;
        }
    }
    return res;
}

#endif
