#include "GraphGenerator.h"
#include <algorithm>      // std::min, std::max
#include <numeric>        // std::iota (если понадобится)
#include <stdexcept>      // std::invalid_argument
#include <random>         // std::mt19937, std::random_device, std::uniform_int_distribution

// Инициализация статических членов
int GraphGenerator::vertex_counter_ = 0;
std::mt19937 GraphGenerator::rng_(std::random_device{}());

int GraphGenerator::getNextVertexId() {
    return vertex_counter_++;
}

// K_n - Полный граф
Graph GraphGenerator::generateComplete(int n) {
    if (n < 1) throw std::invalid_argument("n must be >= 1");
    
    Graph g(n);
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            g.addEdge(i, j);
        }
    }
    return g;
}

// C_n - Цикл
Graph GraphGenerator::generateCycle(int n) {
    if (n < 3) throw std::invalid_argument("Cycle requires n >= 3");
    
    Graph g(n);
    for (int i = 0; i < n; i++) {
        g.addEdge(i, (i + 1) % n);
    }
    return g;
}

// P_n - Путь
Graph GraphGenerator::generatePath(int n) {
    if (n < 1) throw std::invalid_argument("n must be >= 1");
    
    Graph g(n);
    for (int i = 0; i < n - 1; i++) {
        g.addEdge(i, i + 1);
    }
    return g;
}

// S_n - Звезда
Graph GraphGenerator::generateStar(int n) {
    if (n < 2) throw std::invalid_argument("Star requires n >= 2");
    
    Graph g(n);
    for (int i = 1; i < n; i++) {
        g.addEdge(0, i);
    }
    return g;
}

// T_n - Дерево (случайное)
Graph GraphGenerator::generateTree(int n) {
    if (n < 1) throw std::invalid_argument("n must be >= 1");
    
    Graph g(n);
    
    for (int i = 1; i < n; i++) {
        std::uniform_int_distribution<> dist(0, i - 1);
        int parent = dist(rng_);
        g.addEdge(parent, i);
    }
    return g;
}

// W_n - Колесо
Graph GraphGenerator::generateWheel(int n) {
    if (n < 4) throw std::invalid_argument("Wheel requires n >= 4");
    
    Graph g(n);
    for (int i = 1; i < n; i++) {
        g.addEdge(0, i); // Спицы
        g.addEdge(i, (i % (n - 1)) + 1); // Обод
    }
    return g;
}

// K_n,m - Полный двудольный
Graph GraphGenerator::generateCompleteBipartite(int n, int m) {
    if (n < 1 || m < 1) throw std::invalid_argument("n and m must be >= 1");
    
    Graph g(n + m);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            g.addEdge(i, n + j);
        }
    }
    return g;
}

// №10 - Граф с заданным количеством компонент связности
Graph GraphGenerator::generateWithComponents(int n, int componentCount) {
    if (componentCount < 1 || componentCount > n) {
        throw std::invalid_argument("Invalid component count");
    }
    
    Graph g(n);
    int verticesPerComponent = n / componentCount;
    int remainder = n % componentCount;
    
    int start = 0;
    for (int c = 0; c < componentCount; c++) {
        int size = verticesPerComponent + (c < remainder ? 1 : 0);
        for (int i = start; i < start + size; i++) {
            for (int j = i + 1; j < start + size; j++) {
                g.addEdge(i, j);
            }
        }
        start += size;
    }
    return g;
}

// №11 - Граф с заданным количеством мостов
Graph GraphGenerator::generateWithBridges(int n, int bridgeCount) {
    if (bridgeCount < 0 || bridgeCount >= n) {
        throw std::invalid_argument("Invalid bridge count");
    }
    
    Graph g(n);
    int verticesUsed = 0;
    int bridgesPlaced = 0;
    
    int componentSize = std::min(3, n - bridgeCount);
    for (int i = 0; i < componentSize - 1; i++) {
        g.addEdge(i, i + 1);
    }
    if (componentSize >= 3) {
        g.addEdge(0, componentSize - 1);
    }
    verticesUsed += componentSize;
    
    while (bridgesPlaced < bridgeCount && verticesUsed < n) {
        int prevVertex = verticesUsed - 1;
        
        int remainingVertices = n - verticesUsed;
        int remainingBridges = bridgeCount - bridgesPlaced;
        int size = std::min(3, remainingVertices - remainingBridges + 1);
        if (size < 1) size = 1;
        
        g.addEdge(prevVertex, verticesUsed);
        bridgesPlaced++;
        
        for (int i = 0; i < size - 1 && verticesUsed + i + 1 < n; i++) {
            g.addEdge(verticesUsed + i, verticesUsed + i + 1);
        }
        if (size >= 3 && verticesUsed + size - 1 < n) {
            g.addEdge(verticesUsed, verticesUsed + size - 1);
        }
        
        verticesUsed += size;
    }
    
    while (verticesUsed < n) {
        g.addEdge(n - 2, n - 1);
        verticesUsed++;
    }
    
    return g;
}

// №12 - Граф с заданным количеством точек сочленения
Graph GraphGenerator::generateWithArticulationPoints(int n, int apCount) {
    if (apCount < 0 || apCount >= n - 2) {
        throw std::invalid_argument("Invalid articulation point count");
    }
    
    Graph g(n);
    int currentVertex = 0;
    int apPlaced = 0;
    
    if (n >= 3) {
        g.addEdge(0, 1);
        g.addEdge(1, 2);
        g.addEdge(2, 0);
        currentVertex = 3;
    }
    
    while (apPlaced < apCount && currentVertex < n) {
        int articulationPoint = currentVertex - 1;
        
        if (currentVertex + 1 < n) {
            g.addEdge(articulationPoint, currentVertex);
            g.addEdge(currentVertex, currentVertex + 1);
            g.addEdge(currentVertex + 1, articulationPoint);
            currentVertex += 2;
            apPlaced++;
        } else if (currentVertex < n) {
            g.addEdge(articulationPoint, currentVertex);
            currentVertex++;
            apPlaced++;
        }
    }
    
    while (currentVertex < n) {
        g.addEdge(n - 2, n - 1);
        currentVertex++;
    }
    
    return g;
}

// G(n, p) - Случайный граф Эрдёша-Реньи
Graph GraphGenerator::generateRandom(int n, double probability) {
    if (n < 1) throw std::invalid_argument("n must be >= 1");
    if (probability < 0.0 || probability > 1.0) {
        throw std::invalid_argument("Probability must be in [0, 1]");
    }
    
    Graph g(n);
    std::uniform_real_distribution<> dist(0.0, 1.0);
    
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (dist(rng_) < probability) {
                g.addEdge(i, j);
            }
        }
    }
    return g;
}

Graph GraphGenerator::generateRandomCycle(int n) {
    return generateCycle(n);
}

Graph GraphGenerator::generateRandomSpanningTree(int n) {
    return generateTree(n);
}