#ifndef MAXFLOW_H
#define MAXFLOW_H

#include <vector>
#include <queue>
#include <climits>

struct EdgeFlow {
    int to;
    long long cap;
    int rev;
    EdgeFlow(int _to=0, long long _cap=0, int _rev=0): to(_to), cap(_cap), rev(_rev) {}
};

struct MaxFlow {
    int N;
    std::vector<std::vector<EdgeFlow>> G;
    MaxFlow(int n=0): N(n), G(n) {}
    void addEdge(int u,int v,long long c){
        G[u].emplace_back(v,c,(int)G[v].size());
        G[v].emplace_back(u,0,(int)G[u].size()-1);
    }
    long long bfsAug(int s,int t, std::vector<int>& parentNode, std::vector<int>& parentEdge){
        std::fill(parentNode.begin(), parentNode.end(), -1);
        std::queue<int> q;
        parentNode[s]=s; parentEdge[s]=-1;
        std::vector<long long> flow(N,0);
        flow[s] = LLONG_MAX;
        q.push(s);
        while(!q.empty()){
            int u = q.front(); q.pop();
            for(int i=0;i<(int)G[u].size();++i){
                EdgeFlow &e = G[u][i];
                if(parentNode[e.to] == -1 && e.cap > 0){
                    parentNode[e.to] = u;
                    parentEdge[e.to] = i;
                    flow[e.to] = std::min(flow[u], e.cap);
                    if(e.to == t) return flow[t];
                    q.push(e.to);
                }
            }
        }
        return 0;
    }
    long long maxflow(int s,int t){
        long long flow = 0;
        std::vector<int> parentNode(N), parentEdge(N);
        while(true){
            long long aug = bfsAug(s,t,parentNode,parentEdge);
            if(aug == 0) break;
            flow += aug;
            int v = t;
            while(v != s){
                int u = parentNode[v]; int ei = parentEdge[v];
                EdgeFlow &e = G[u][ei];
                e.cap -= aug;
                G[v][e.rev].cap += aug;
                v = u;
            }
        }
        return flow;
    }
};

#endif
