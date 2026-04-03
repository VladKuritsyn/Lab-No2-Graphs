#include "DimacsParser.h"
#include <fstream>      // std::ifstream
#include <sstream>      // std::stringstream, std::istringstream
#include <string>       // std::string
#include <iostream>

Graph DimacsParser::parse(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open file: " + filename);
    }
    
    std::stringstream buffer;
    buffer << file.rdbuf();
    return parseFromString(buffer.str());
}

Graph DimacsParser::parseFromString(const std::string& data) {
    std::istringstream iss(data);
    std::string line;
    
    int vertices = 0;
    int edges = 0;
    
    while (std::getline(iss, line)) {
        if (line.empty()) continue;
        
        if (line[0] == 'c') continue;
        else if (line[0] == 'p') {
            parseProblemLine(line, vertices, edges);
            break;
        }
    }
    
    if (vertices == 0) {
        throw std::runtime_error("No problem line found in DIMACS file");
    }
    
    Graph g(vertices);
    
    iss.clear();
    iss.str(data);
    
    while (std::getline(iss, line)) {
        if (line.empty() || line[0] == 'c' || line[0] == 'p') continue;
        
        if (line[0] == 'e') {
            parseEdgeLine(line, g);
        }
    }
    
    return g;
}

void DimacsParser::parseProblemLine(const std::string& line, int& vertices, int& edges) {
    std::istringstream iss(line);
    std::string p, edge;
    iss >> p >> edge >> vertices >> edges;
    
    if (p != "p" || edge != "edge") {
        throw std::runtime_error("Invalid problem line format");
    }
}

void DimacsParser::parseEdgeLine(const std::string& line, Graph& g) {
    std::istringstream iss(line);
    std::string e;
    int from, to;
    iss >> e >> from >> to;
    
    if (e != "e") {
        throw std::runtime_error("Invalid edge line format");
    }
    
    g.addEdge(from - 1, to - 1);
}