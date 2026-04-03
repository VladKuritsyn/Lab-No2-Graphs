#ifndef GRAPH_H
#define GRAPH_H

#include <vector>
#include <optional>
#include <unordered_map>

class Graph {
private:
    int vertex_count_;
    int edge_count_;
    std::vector<std::vector<int>> adjacency_list_;

    std::optional<int> diameter_cache_;
    std::optional<double> density_cache_;
    std::optional<int> components_cache_;

    std::optional<bool> is_bipartite_cache_;
    std::optional<double> transitivity_cache_;

    std::optional<int> bridges_count_cache_;
    std::optional<int> articulation_points_count_cache_;
    std::vector<std::pair<int, int>> bridges_list_;
    std::vector<int> articulation_points_list_;
    
    void dfsBridges(int v, int parent, std::vector<int>& disc,
                    std::vector<int>& low, std::vector<std::pair<int, int>>& bridges,
                    int& timer);
    
    void dfsArticulationPoints(int v, int parent, std::vector<int>& disc,
                                std::vector<int>& low, std::vector<int>& ap,
                                std::vector<bool>& visited, int& timer);


public:
    Graph(int vertices = 0);
    
    // Базовые операции
    void addEdge(int from, int to);
    void addVertex();
    bool hasEdge(int from, int to) const;
    bool hasVertex(int v) const;
    
    // Геттеры
    int vertexCount() const { return vertex_count_; }
    int edgeCount() const { return edge_count_; }
    const std::vector<int>& getNeighbors(int v) const;
    
    // Метрики (с кешированием)
    double getDensity();
    int getDiameter();
    int getConnectedComponents();

    bool isBipartite();                    // Проверка на двудольность
    double getTransitivity();    // Коэффициент кластеризации  

    // НОВЫЕ: Мосты и точки сочленения
    int getBridgesCount();                              // Количество мостов
    int getArticulationPointsCount();                   // Количество точек сочленения
    std::vector<std::pair<int, int>> getBridgesList();  // Список мостов (рёбра)
    std::vector<int> getArticulationPointsList();       // Список точек сочленения (вершины)
    
    // Сброс кеша (вызывать при изменении графа)
    void clearCache();
};

#endif // GRAPH_H