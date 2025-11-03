#ifndef TSP_H
#define TSP_H

#include <vector>
#include <algorithm>
#include <cmath>

inline std::pair<std::vector<int>, double> tspHeldKarp(const std::vector<std::vector<double>>& dist){
    int N = (int)dist.size();
    if(N==0) return {{},0.0};
    if(N==1) return {{0},0.0};
    int FULL = 1<<N;
    const double INF = 1e18;
    std::vector<std::vector<double>> dp(FULL, std::vector<double>(N, INF));
    std::vector<std::vector<int>> parent(FULL, std::vector<int>(N, -1));
    dp[1<<0][0] = 0.0;
    for(int mask=0; mask<FULL; ++mask){
        for(int u=0; u<N; ++u){
            if(!(mask & (1<<u))) continue;
            double cur = dp[mask][u];
            if(cur >= INF) continue;
            for(int v=0; v<N; ++v){
                if(mask & (1<<v)) continue;
                double nd = cur + dist[u][v];
                int nmask = mask | (1<<v);
                if(nd < dp[nmask][v]){ dp[nmask][v] = nd; parent[nmask][v] = u; }
            }
        }
    }
    double best = INF; int last=-1; int all = FULL - 1;
    for(int i=1;i<N;i++){
        double cand = dp[all][i] + dist[i][0];
        if(cand < best){ best = cand; last = i; }
    }
    if(last == -1) return {{},0.0};
    std::vector<int> path;
    int mask = all; int cur = last;
    while(cur != -1){
        path.push_back(cur);
        int p = parent[mask][cur];
        if(p == -1) break;
        mask ^= (1<<cur);
        cur = p;
    }
    if(path.back() != 0) path.push_back(0);
    std::reverse(path.begin(), path.end());
    return {path, best};
}

inline double tourLength(const std::vector<int>& tour, const std::vector<std::vector<double>>& dist){
    double s=0.0; int n=(int)tour.size();
    if(n<=1) return 0.0;
    for(int i=0;i<n-1;i++) s += dist[tour[i]][tour[i+1]];
    s += dist[tour[n-1]][tour[0]];
    return s;
}

inline std::vector<int> nearestNeighbour(int N, const std::vector<std::vector<double>>& dist){
    std::vector<int> tour; tour.reserve(N);
    std::vector<char> used(N,0);
    int cur = 0; tour.push_back(cur); used[cur]=1;
    for(int k=1;k<N;k++){
        int best=-1; double bd=1e18;
        for(int j=0;j<N;j++) if(!used[j] && dist[cur][j] < bd){ bd = dist[cur][j]; best = j; }
        if(best==-1) break;
        tour.push_back(best); used[best]=1; cur = best;
    }
    return tour;
}

inline std::vector<int> twoOptImprove(std::vector<int> tour, const std::vector<std::vector<double>>& dist){
    int n=(int)tour.size();
    if(n<4) return tour;
    bool improved = true;
    while(improved){
        improved = false;
        for(int i=1;i<n-1 && !improved;i++){
            for(int k=i+1;k<n && !improved;k++){
                int a=tour[i-1], b=tour[i], c=tour[k], d=tour[(k+1)%n];
                double delta = dist[a][c] + dist[b][d] - (dist[a][b] + dist[c][d]);
                if(delta < -1e-9){
                    std::reverse(tour.begin()+i, tour.begin()+k+1);
                    improved = true;
                }
            }
        }
    }
    return tour;
}

#endif 
