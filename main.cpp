/*
Compilacion: g++ -std=c++17 -O2 main.cpp -o programa.exe
Ejecucion: .\programa.exe entrada.txt
*/
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <iomanip>

#include "util.h"
#include "dsu_mst.h"
#include "tsp.h"
#include "maxflow.h"
#include "voronoi.h"

int main(int argc, char* argv[]){
    std::string text;
    if(argc > 1){
        std::ifstream fin(argv[1]);
        if(!fin){
            std::cerr << "Error: No se pudo abrir el archivo: " << argv[1] << "\n";
            return 1;
        }
        std::ostringstream buf;
        buf << fin.rdbuf();
        text = buf.str();
    } else {
        std::ostringstream buf;
        buf << std::cin.rdbuf();
        text = buf.str();
    }

    auto nums = parseAllNumbers(text);
    if(nums.empty()){
        std::cerr << "Error: No se encontraron números en la entrada.\n";
        return 1;
    }

    if(nums.size() < 1){
        std::cerr << "Error: Entrada demasiado corta.\n";
        return 1;
    }
    int N = (int) std::llround(nums[0]);
    if(N <= 0){
        std::cerr << "Error: N debe ser un entero positivo.\n";
        return 1;
    }

    long long expected = 1LL + 2LL * N * N + 2LL * N;
    if((long long)nums.size() < expected){
        std::cerr << "Error: Entrada incompleta.\n";
        std::cerr << "Se encontraron " << nums.size() << " números, ";
        std::cerr << "pero se esperaban " << expected << " para N=" << N << ".\n";
        return 1;
    }

    size_t pos = 1;
    std::vector<std::vector<double>> dist(N, std::vector<double>(N, 0.0));
    for(int i = 0; i < N; i++){
        for(int j = 0; j < N; j++){
            dist[i][j] = nums[pos++];
        }
    }

    std::vector<std::vector<long long>> cap(N, std::vector<long long>(N, 0));
    for(int i = 0; i < N; i++){
        for(int j = 0; j < N; j++){
            cap[i][j] = (long long) llround(nums[pos++]);
        }
    }

    std::vector<Pt> centers;
    for(int i = 0; i < N; i++){
        double x = nums[pos++];
        double y = nums[pos++];
        centers.push_back({x, y});
    }

    auto mst = computeMST(N, dist);
    std::cout << "1) Forma óptima de cablear las colonias con fibra:\n";
    double totalMST = 0.0;
    for(const auto &e : mst){
        std::cout << "(" << idxToLabel(e.first) << "," << idxToLabel(e.second) << ")\n";
        totalMST += dist[e.first][e.second];
    }
    std::cout << "Costo total del cableado: " << std::fixed << std::setprecision(2) 
              << totalMST << " km\n\n";
    std::cout << "2) Ruta para visitar cada colonia exactamente una vez:\n";
    if(N <= 20){
        auto res = tspHeldKarp(dist);
        if(res.first.empty()){
            std::cout << "No se encontro solucion TSP.\n";
        } else {
            for(size_t i = 0; i < res.first.size(); i++){
                std::cout << idxToLabel(res.first[i]);
                if(i + 1 < res.first.size()) std::cout << " -> ";
            }
            std::cout << " -> " << idxToLabel(res.first[0]) << "\n";
            std::cout << "Distancia total de la ruta: " << std::fixed << std::setprecision(2)
                      << res.second << " km\n";
        }
    } else {
        std::cout << "(Nota: N > 20, usando algoritmo aproximado)\n";
        auto approx = nearestNeighbour(N, dist);
        approx = twoOptImprove(approx, dist);
        double approxLen = tourLength(approx, dist);
        
        for(size_t i = 0; i < approx.size(); i++){
            std::cout << idxToLabel(approx[i]);
            if(i + 1 < approx.size()) std::cout << " -> ";
        }
        std::cout << " -> " << idxToLabel(approx[0]) << "\n";
        std::cout << "Distancia total aproximada: " << std::fixed << std::setprecision(2)
                  << approxLen << " km\n";
    }
    std::cout << "\n";
    std::cout << "3) Flujo maximo de informacion del nodo inicial al nodo final:\n";
    MaxFlow mf(N);
    for(int i = 0; i < N; i++){
        for(int j = 0; j < N; j++){
            if(cap[i][j] > 0){
                mf.addEdge(i, j, cap[i][j]);
            }
        }
    }
    long long maxflow = mf.maxflow(0, N - 1);
    std::cout << "Flujo maximo de " << idxToLabel(0) << " a " << idxToLabel(N-1) 
              << ": " << maxflow << " unidades\n\n";

    std::cout << "4) Polígonos de Voronoi (area de cobertura por central):\n";
    auto cells = computeVoronoi(centers);
    std::cout << std::fixed << std::setprecision(2);
    
    for(int i = 0; i < (int)cells.size(); i++){
        std::cout << "Central " << idxToLabel(i) 
                  << " ubicada en (" << centers[i].x << ", " << centers[i].y << "):\n";
        std::cout << "[";
        for(size_t k = 0; k < cells[i].size(); k++){
            std::cout << "(" << cells[i][k].x << ", " << cells[i][k].y << ")";
            if(k + 1 < cells[i].size()) std::cout << ", ";
        }
        std::cout << "]\n\n";
    }

    return 0;
}