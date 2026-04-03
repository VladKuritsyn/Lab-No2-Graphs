#include "Serializer.h"
#include <sstream>
#include <set>

// === GraphViz Serializer ===

void GraphVizSerializer::save(const Graph& g, const std::string& filename) {
    saveWithHighlight(g, filename);
}

std::string GraphVizSerializer::toString(const Graph& g) {
    return generateDot(g);
}

void GraphVizSerializer::saveWithHighlight(const Graph& g, const std::string& filename,
                                           const std::vector<int>& highlightedEdges,
                                           const std::string& highlightColor) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open file: " + filename);
    }
    file << generateDot(g, highlightedEdges, highlightColor);
}

std::string GraphVizSerializer::generateDot(const Graph& g, 
                                            const std::vector<int>& highlightedEdges,
                                            const std::string& highlightColor) {
    std::ostringstream oss;
    oss << "graph G {\n";
    oss << "  rankdir=LR;\n";
    oss << "  node [shape=circle, style=filled, fillcolor=lightblue];\n";
    
    // Создаём множество подсвеченных рёбер для быстрого поиска
    std::set<std::pair<int, int>> highlighted;
    for (size_t i = 0; i < highlightedEdges.size(); i += 2) {
        if (i + 1 < highlightedEdges.size()) {
            int u = highlightedEdges[i];
            int v = highlightedEdges[i + 1];
            if (u > v) std::swap(u, v);
            highlighted.insert({u, v});
        }
    }
    
    // Выводим рёбра
    for (int v = 0; v < g.vertexCount(); v++) {
        for (int neighbor : g.getNeighbors(v)) {
            if (neighbor > v) { // Чтобы не дублировать рёбра
                int u = v;
                int w = neighbor;
                if (u > w) std::swap(u, w);
                
                if (highlighted.count({u, w})) {
                    oss << "  " << u << " -- " << w 
                        << " [color=" << highlightColor << ", penwidth=2.0];\n";
                } else {
                    oss << "  " << u << " -- " << w << ";\n";
                }
            }
        }
    }
    
    oss << "}\n";
    return oss.str();
}

// === Edges Serializer ===

void EdgesSerializer::save(const Graph& g, const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open file: " + filename);
    }
    file << toString(g);
}

std::string EdgesSerializer::toString(const Graph& g) {
    std::ostringstream oss;
    for (int v = 0; v < g.vertexCount(); v++) {
        for (int neighbor : g.getNeighbors(v)) {
            if (neighbor > v) { // Чтобы не дублировать рёбра
                oss << v << " " << neighbor << "\n";
            }
        }
    }
    return oss.str();
}

// GML Serializer 

void GmlSerializer::save(const Graph& g, const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open file: " + filename);
    }
    file << toString(g);
}

std::string GmlSerializer::toString(const Graph& g) {
    std::ostringstream oss;
    
    oss << "graph [\n";
    oss << "  directed 0\n";
    
    // Выводим вершины
    for (int v = 0; v < g.vertexCount(); v++) {
        oss << "  node [\n";
        oss << "    id " << v << "\n";
        oss << "    label \"" << v << "\"\n";
        oss << "  ]\n";
    }
    
    // Выводим рёбра
    for (int v = 0; v < g.vertexCount(); v++) {
        for (int neighbor : g.getNeighbors(v)) {
            if (neighbor > v) { // Чтобы не дублировать
                oss << "  edge [\n";
                oss << "    source " << v << "\n";
                oss << "    target " << neighbor << "\n";
                oss << "  ]\n";
            }
        }
    }
    
    oss << "]\n";
    return oss.str();
}