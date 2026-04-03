#ifndef GRAPH_GENERATOR_H
#define GRAPH_GENERATOR_H

#include "Graph.h"
#include <random>
#include <stdexcept>

class GraphGenerator {
public:
    // Простые генераторы
    static Graph generateComplete(int n);           // K_n - полный граф
    static Graph generateCycle(int n);              // C_n - цикл
    static Graph generatePath(int n);               // P_n - путь
    static Graph generateStar(int n);               // S_n - звезда
    static Graph generateTree(int n);               // T_n - дерево
    static Graph generateWheel(int n);              // W_n - колесо
    static Graph generateCompleteBipartite(int n, int m); // K_n,m
    
    // Сложные генераторы (обязательные для оценки 6)
    static Graph generateWithBridges(int n, int bridgeCount);      // №11
    static Graph generateWithArticulationPoints(int n, int apCount); // №12
    static Graph generateWithComponents(int n, int componentCount);  // №10
    
    // Случайные
    static Graph generateRandom(int n, double probability);   // G(n, p)
    static Graph generateRandomCycle(int n);                  // Случайный цикл
    static Graph generateRandomSpanningTree(int n);           // Случайный остов
    
    // Вспомогательный (для нумерации вершин)
    static int getNextVertexId();
    
private:
    static int vertex_counter_;
    static std::mt19937 rng_;
};

#endif // GRAPH_GENERATOR_H