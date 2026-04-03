#include "MatrixParser.h"
#include <fstream>      // std::ifstream
#include <sstream>      // std::stringstream, std::istringstream
#include <vector>       // std::vector
#include <string>       // std::string
#include <iostream>     // std::cout (для отладки)

Graph MatrixParser::parse(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open file: " + filename);
    }
    
    std::stringstream buffer;
    buffer << file.rdbuf();
    return parseFromString(buffer.str());
}

Graph MatrixParser::parseFromString(const std::string& data) {
    auto matrix = parseMatrix(data);
    int n = matrix.size();
    
    Graph g(n);
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (matrix[i][j] == 1) {
                g.addEdge(i, j);
            }
        }
    }
    
    return g;
}

std::vector<std::vector<int>> MatrixParser::parseMatrix(const std::string& data) {
    std::istringstream iss(data);
    std::string line;
    std::vector<std::vector<int>> matrix;
    
    while (std::getline(iss, line)) {
        if (line.empty() || line[0] == '#') continue;
        
        std::istringstream lineStream(line);
        std::vector<int> row;
        int value;
        while (lineStream >> value) {
            row.push_back(value);
        }
        if (!row.empty()) {
            matrix.push_back(row);
        }
    }
    
    return matrix;
}