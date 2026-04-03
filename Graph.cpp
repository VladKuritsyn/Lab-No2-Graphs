#include "Graph.h"
#include <algorithm>
#include <queue>
#include <limits>
#include <set>

Graph::Graph(int vertices) 
    : vertex_count_(vertices), edge_count_(0), 
      adjacency_list_(vertices) {}

void Graph::addEdge(int from, int to) {
    if (!hasVertex(from) || !hasVertex(to)) return;
    if (hasEdge(from, to)) return; // Без дубликатов
    
    adjacency_list_[from].push_back(to);
    adjacency_list_[to].push_back(from); // Неориентированный граф
    edge_count_++;
    clearCache();
}

void Graph::addVertex() {
    adjacency_list_.push_back(std::vector<int>());
    vertex_count_++;
    clearCache();
}

bool Graph::hasEdge(int from, int to) const {
    if (!hasVertex(from) || !hasVertex(to)) return false;
    return std::find(adjacency_list_[from].begin(), 
                     adjacency_list_[from].end(), to) 
           != adjacency_list_[from].end();
}

bool Graph::hasVertex(int v) const {
    return v >= 0 && v < vertex_count_;
}

const std::vector<int>& Graph::getNeighbors(int v) const {
    return adjacency_list_[v];
}

void Graph::clearCache() {
    diameter_cache_.reset();
    density_cache_.reset();
    components_cache_.reset();
    is_bipartite_cache_.reset();    
    transitivity_cache_.reset(); 
    bridges_count_cache_.reset();              
    articulation_points_count_cache_.reset(); 
    bridges_list_.clear();                    
    articulation_points_list_.clear();         
}

double Graph::getDensity() {
    if (density_cache_.has_value()) return density_cache_.value();
    
    if (vertex_count_ <= 1) {
        density_cache_ = 0.0;
        return 0.0;
    }
    
    double max_edges = (double)vertex_count_ * (vertex_count_ - 1) / 2.0;
    double density = edge_count_ / max_edges;
    density_cache_ = density;
    return density;
}

int Graph::getConnectedComponents() {
    if (components_cache_.has_value()) return components_cache_.value();
    
    std::vector<bool> visited(vertex_count_, false);
    int components = 0;
    
    for (int start = 0; start < vertex_count_; start++) {
        if (!visited[start]) {
            components++;
            std::queue<int> q;
            q.push(start);
            visited[start] = true;
            
            while (!q.empty()) {
                int v = q.front(); q.pop();
                for (int neighbor : adjacency_list_[v]) {
                    if (!visited[neighbor]) {
                        visited[neighbor] = true;
                        q.push(neighbor);
                    }
                }
            }
        }
    }
    
    components_cache_ = components;
    return components;
}

int Graph::getDiameter() {
    if (diameter_cache_.has_value()) return diameter_cache_.value();
    
    if (vertex_count_ == 0) {
        diameter_cache_ = 0;
        return 0;
    }
    
    int max_dist = 0;
    
    for (int start = 0; start < vertex_count_; start++) {
        std::vector<int> dist(vertex_count_, -1);
        std::queue<int> q;
        q.push(start);
        dist[start] = 0;
        
        while (!q.empty()) {
            int v = q.front(); q.pop();
            for (int neighbor : adjacency_list_[v]) {
                if (dist[neighbor] == -1) {
                    dist[neighbor] = dist[v] + 1;
                    max_dist = std::max(max_dist, dist[neighbor]);
                    q.push(neighbor);
                }
            }
        }
    }
    
    diameter_cache_ = max_dist;
    return max_dist;
}

bool Graph::isBipartite() {
    if (is_bipartite_cache_.has_value()) {
        return is_bipartite_cache_.value();
    }
    
    if (vertex_count_ == 0) {
        is_bipartite_cache_ = true;
        return true;
    }
    
    // Цвета: -1 = не окрашен, 0 = цвет A, 1 = цвет B
    std::vector<int> colors(vertex_count_, -1);
    std::queue<int> q;
    
    for (int start = 0; start < vertex_count_; start++) {
        if (colors[start] != -1) continue; // Уже посещён
        
        colors[start] = 0;
        q.push(start);
        
        while (!q.empty()) {
            int v = q.front(); q.pop();
            
            for (int neighbor : adjacency_list_[v]) {
                if (colors[neighbor] == -1) {
                    // Красим в противоположный цвет
                    colors[neighbor] = 1 - colors[v];
                    q.push(neighbor);
                } else if (colors[neighbor] == colors[v]) {
                    // Сосед того же цвета → не двудольный
                    is_bipartite_cache_ = false;
                    return false;
                }
            }
        }
    }
    
    is_bipartite_cache_ = true;
    return true;
}

double Graph::getTransitivity() {
    if (transitivity_cache_.has_value()) {
        return transitivity_cache_.value();
    }
    
    if (vertex_count_ < 3) {
        transitivity_cache_ = 0.0;
        return 0.0;
    }
    
    int triangles = 0;
    int triads = 0;
    
    for (int v = 0; v < vertex_count_; v++) {
        int degree = adjacency_list_[v].size();
        if (degree < 2) continue;
        
        // Количество триад с центром в v = C(degree, 2)
        triads += degree * (degree - 1) / 2;
        
        // Считаем треугольники через вершину v
        for (size_t i = 0; i < adjacency_list_[v].size(); i++) {
            for (size_t j = i + 1; j < adjacency_list_[v].size(); j++) {
                int u = adjacency_list_[v][i];
                int w = adjacency_list_[v][j];
                if (hasEdge(u, w)) {
                    triangles++;
                }
            }
        }
    }
    
    // Транзитивность = 3 * треугольники / триады
    // (умножаем на 3, т.к. каждый треугольник считаем 3 раза — для каждой вершины)
    double result = (triads > 0) ? ((double)triangles / triads) : 0.0;
    transitivity_cache_ = result;
    return result;
}

// ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ ДЛЯ DFS

void Graph::dfsBridges(int v, int parent, std::vector<int>& disc, 
                       std::vector<int>& low, std::vector<std::pair<int, int>>& bridges, 
                       int& timer) {
    disc[v] = low[v] = ++timer;
    
    for (int neighbor : adjacency_list_[v]) {
        if (neighbor == parent) continue;
        
        if (disc[neighbor] == -1) {
            dfsBridges(neighbor, v, disc, low, bridges, timer);
            low[v] = std::min(low[v], low[neighbor]);
            
            if (low[neighbor] > disc[v]) {
                bridges.push_back({v, neighbor});
            }
        } else {
            low[v] = std::min(low[v], disc[neighbor]);
        }
    }
}

void Graph::dfsArticulationPoints(int v, int parent, std::vector<int>& disc,
                                   std::vector<int>& low, std::vector<int>& ap,
                                   std::vector<bool>& visited, int& timer) {
    int children = 0;
    disc[v] = low[v] = ++timer;
    visited[v] = true;
    
    for (int neighbor : adjacency_list_[v]) {
        if (neighbor == parent) continue;
        
        if (visited[neighbor]) {
            low[v] = std::min(low[v], disc[neighbor]);
        } else {
            children++;
            dfsArticulationPoints(neighbor, v, disc, low, ap, visited, timer);
            low[v] = std::min(low[v], low[neighbor]);
            
            // v — точка сочленения, если:
            // 1. v — корень и имеет более 1 ребёнка
            // 2. v — не корень и low[neighbor] >= disc[v]
            if (parent == -1 && children > 1) {
                ap.push_back(v);
            }
            if (parent != -1 && low[neighbor] >= disc[v]) {
                ap.push_back(v);
            }
        }
    }
}

//МОСТЫ

int Graph::getBridgesCount() {
    if (bridges_count_cache_.has_value()) {
        return bridges_count_cache_.value();
    }
    
    std::vector<std::pair<int, int>> bridges;
    getBridgesList(); // Заполняет bridges_list_
    
    bridges_count_cache_ = bridges_list_.size();
    return bridges_count_cache_.value();
}

std::vector<std::pair<int, int>> Graph::getBridgesList() {
    if (!bridges_list_.empty() || bridges_count_cache_.has_value()) {
        return bridges_list_;
    }
    
    std::vector<int> disc(vertex_count_, -1);
    std::vector<int> low(vertex_count_, -1);
    int timer = 0;
    
    for (int i = 0; i < vertex_count_; i++) {
        if (disc[i] == -1) {
            dfsBridges(i, -1, disc, low, bridges_list_, timer);
        }
    }
    
    bridges_count_cache_ = bridges_list_.size();
    return bridges_list_;
}

//ТОЧКИ СОЧЛЕНЕНИЯ

int Graph::getArticulationPointsCount() {
    if (articulation_points_count_cache_.has_value()) {
        return articulation_points_count_cache_.value();
    }
    
    getArticulationPointsList(); // Заполняет articulation_points_list_
    
    articulation_points_count_cache_ = articulation_points_list_.size(); 
    return articulation_points_count_cache_.value();
}

std::vector<int> Graph::getArticulationPointsList() {
    if (!articulation_points_list_.empty() || articulation_points_count_cache_.has_value()) {
        return articulation_points_list_;
    }
    
    std::vector<int> disc(vertex_count_, -1);
    std::vector<int> low(vertex_count_, -1);
    std::vector<bool> visited(vertex_count_, false);
    int timer = 0;
    
    for (int i = 0; i < vertex_count_; i++) {
        if (!visited[i]) {
            dfsArticulationPoints(i, -1, disc, low, articulation_points_list_, visited, timer);
        }
    }
    
    // Удаляем дубликаты
    std::sort(articulation_points_list_.begin(), articulation_points_list_.end());
    articulation_points_list_.erase(
        std::unique(articulation_points_list_.begin(), articulation_points_list_.end()),
        articulation_points_list_.end()
    );
    
    articulation_points_count_cache_ = articulation_points_list_.size();
    return articulation_points_list_;
}