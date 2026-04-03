#ifndef SERIALIZER_H
#define SERIALIZER_H

#include "Graph.h"
#include <string>
#include <fstream>
#include <vector>

class GraphSerializer {
public:
    virtual ~GraphSerializer() = default;
    virtual void save(const Graph& g, const std::string& filename) = 0;
    virtual std::string toString(const Graph& g) = 0;
};

// Сериализатор в формат GraphViz (.dot)
class GraphVizSerializer : public GraphSerializer {
public:
    void save(const Graph& g, const std::string& filename) override;
    std::string toString(const Graph& g) override;
    
    void saveWithHighlight(const Graph& g, const std::string& filename,
                          const std::vector<int>& highlightedEdges = {},
                          const std::string& highlightColor = "red");
    
    // Сделал публичным для тестов
    std::string generateDot(const Graph& g, 
                           const std::vector<int>& highlightedEdges = {},
                           const std::string& highlightColor = "red");
                           
};

// Сериализатор в формат .edges (список рёбер)
class EdgesSerializer : public GraphSerializer {
public:
    void save(const Graph& g, const std::string& filename) override;
    std::string toString(const Graph& g) override;
};

// GML Serializer 
class GmlSerializer : public GraphSerializer {
public:
    void save(const Graph& g, const std::string& filename) override;
    std::string toString(const Graph& g) override;
};

#endif