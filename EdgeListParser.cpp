#include "EdgeListParser.h"
#include <fstream>      // std::ifstream
#include <sstream>      // std::stringstream, std::istringstream
#include <vector>       // std::vector
#include <string>       // std::string
#include <utility>      // std::pair
#include <algorithm>    // std::max
#include <iostream>

Graph EdgeListParser::parse(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open file: " + filename);
    }
    
    std::stringstream buffer;
    buffer << file.rdbuf();
    return parseFromString(buffer.str());
}

Graph EdgeListParser::parseFromString(const std::string& data) {
    std::istringstream iss(data);
    std::string line;
    
    int maxVertex = -1;
    std::vector<std::pair<int, int>> edges;
    
    while (std::getline(iss, line)) {
        if (line.empty() || line[0] == '#') continue;
        
        std::istringstream lineStream(line);
        int from, to;
        if (lineStream >> from >> to) {
            edges.push_back({from, to});
            maxVertex = std::max(maxVertex, std::max(from, to));
        }
    }
    
    Graph g(maxVertex + 1);
    for (const auto& edge : edges) {
        g.addEdge(edge.first, edge.second);
    }
    
    return g;
}

void EdgeListParser::parseEdge(const std::string& line, Graph& g) {
    std::istringstream iss(line);
    int from, to;
    if (iss >> from >> to) {
        g.addEdge(from, to);
    }
}