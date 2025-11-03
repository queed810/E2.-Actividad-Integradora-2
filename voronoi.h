#ifndef VORONOI_H
#define VORONOI_H

#include <vector>
#include <cmath>
#include "util.h"

inline double evalBisector(const Pt &p, const Pt &a, const Pt &b){
    double dx = b.x - a.x, dy = b.y - a.y;
    double mx = (a.x + b.x)/2.0, my = (a.y + b.y)/2.0;
    return dx*(p.x - mx) + dy*(p.y - my);
}

inline Pt intersectSegLine(const Pt &p, const Pt &q, const Pt &a, const Pt &b){
    double vp = evalBisector(p,a,b), vq = evalBisector(q,a,b);
    double denom = (vp - vq);
    double t = 0.0;
    if(std::fabs(denom) < 1e-12) t = 0.0;
    else t = vp / denom;
    if(t < 0) t = 0; if(t > 1) t = 1;
    return Pt{ p.x + t*(q.x - p.x), p.y + t*(q.y - p.y) };
}

inline std::vector<Pt> clipPolygonWithBisector(const std::vector<Pt>& poly, const Pt &a, const Pt &b){
    std::vector<Pt> out;
    int m = (int)poly.size();
    if(m==0) return out;
    for(int i=0;i<m;i++){
        Pt P = poly[i];
        Pt Q = poly[(i+1)%m];
        double vP = evalBisector(P,a,b);
        double vQ = evalBisector(Q,a,b);
        bool inP = (vP <= 1e-9);
        bool inQ = (vQ <= 1e-9);
        if(inP && inQ) {
            out.push_back(Q);
        } else if(inP && !inQ) {
            out.push_back(intersectSegLine(P,Q,a,b));
        } else if(!inP && inQ) {
            out.push_back(intersectSegLine(P,Q,a,b));
            out.push_back(Q);
        } else {
        }
    }
    std::vector<Pt> res;
    for(auto &pt: out){
        if(res.empty() || std::hypot(res.back().x-pt.x, res.back().y-pt.y) > 1e-8) res.push_back(pt);
    }
    if(res.size() > 1 && std::hypot(res.front().x-res.back().x, res.front().y-res.back().y) < 1e-8) res.pop_back();
    return res;
}

inline std::vector<std::vector<Pt>> computeVoronoi(const std::vector<Pt>& centers){
    int M = (int)centers.size();
    double minx = 1e18, miny = 1e18, maxx = -1e18, maxy = -1e18;
    for(auto &p: centers){
        if(p.x < minx) minx = p.x;
        if(p.y < miny) miny = p.y;
        if(p.x > maxx) maxx = p.x;
        if(p.y > maxy) maxy = p.y;
    }
    double dx = maxx - minx, dy = maxy - miny;
    if(dx < 1.0) dx = 1.0;
    if(dy < 1.0) dy = 1.0;
    double margin = std::max(dx,dy) * 3.0;
    double L = minx - margin, R = maxx + margin, B = miny - margin, T = maxy + margin;
    std::vector<Pt> base = { {L,B}, {R,B}, {R,T}, {L,T} };
    std::vector<std::vector<Pt>> cells(M);
    for(int i=0;i<M;i++){
        std::vector<Pt> poly = base;
        for(int j=0;j<M;j++){
            if(i==j) continue;
            poly = clipPolygonWithBisector(poly, centers[i], centers[j]);
            if(poly.empty()) break;
        }
        cells[i] = poly;
    }
    return cells;
}

#endif 
