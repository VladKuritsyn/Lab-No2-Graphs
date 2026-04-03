#include <iostream>             //cd build                   .\lab.exe save tree 10 dot tree.dot
#include <string>               //cmake --build .             type tree.dot создание визуализации
#include "Graph.h"              //.\tests.exe ("[parser]")
#include "GraphGenerator.h"     //.\lab.exe metrics complete/cycle/path/star/tree/wheel  число
#include "Serializer.h" 

void printUsage() {
    std::cout << "Usage: lab <command> [args]" << std::endl;
    std::cout << "Commands:" << std::endl;
    std::cout << "  generate <type> <n>  - Generate graph (complete, cycle, path, star, tree, wheel)" << std::endl;
    std::cout << "  metrics <type> <n>   - Show all graph metrics" << std::endl;
    std::cout << "  save <type> <n> <format>  - Save graph to file (dot, edges, gml)" << std::endl;
    std::cout << "  help                 - Show this help" << std::endl;
}

int main(int argc, char* argv[]) {
    std::cout << "LabGraphs v1.0" << std::endl;
    
    if (argc < 2) {
        printUsage();
        return 0;
    }
    
    std::string command = argv[1];
    
    if (command == "generate" && argc >= 4) {
        std::string type = argv[2];
        int n = std::stoi(argv[3]);
        
        Graph g(0);
        
        if (type == "complete") g = GraphGenerator::generateComplete(n);
        else if (type == "cycle") g = GraphGenerator::generateCycle(n);
        else if (type == "path") g = GraphGenerator::generatePath(n);
        else if (type == "star") g = GraphGenerator::generateStar(n);
        else if (type == "tree") g = GraphGenerator::generateTree(n);
        else if (type == "wheel") g = GraphGenerator::generateWheel(n);
        else {
            std::cerr << "Unknown graph type: " << type << std::endl;
            return 1;
        }
        
        std::cout << "Generated " << type << " graph with " << n << " vertices" << std::endl;
        std::cout << "Vertices: " << g.vertexCount() << std::endl;
        std::cout << "Edges: " << g.edgeCount() << std::endl;
        std::cout << "Density: " << g.getDensity() << std::endl;
        std::cout << "Components: " << g.getConnectedComponents() << std::endl;
        
    }
    else if (command == "metrics" && argc >= 4) {
        std::string type = argv[2];
        int n = std::stoi(argv[3]);
        
        Graph g(0);
        
        if (type == "complete") g = GraphGenerator::generateComplete(n);
        else if (type == "cycle") g = GraphGenerator::generateCycle(n);
        else if (type == "tree") g = GraphGenerator::generateTree(n);
        else {
            std::cerr << "Unknown graph type: " << type << std::endl;
            return 1;
        }
        
        std::cout << "\n=== Graph Metrics ===" << std::endl;
        std::cout << "Vertices: " << g.vertexCount() << std::endl;
        std::cout << "Edges: " << g.edgeCount() << std::endl;
        std::cout << "Density: " << g.getDensity() << std::endl;
        std::cout << "Diameter: " << g.getDiameter() << std::endl;
        std::cout << "Components: " << g.getConnectedComponents() << std::endl;
        std::cout << "Bipartite: " << (g.isBipartite() ? "Yes" : "No") << std::endl;
        std::cout << "Transitivity: " << g.getTransitivity() << std::endl;
        std::cout << "Bridges: " << g.getBridgesCount() << std::endl;                  
        std::cout << "Articulation Points: " << g.getArticulationPointsCount() << std::endl; 
        std::cout << "=====================\n" << std::endl;
    }
    else if (command == "save" && argc >= 5) {
        std::string type = argv[2];
        int n = std::stoi(argv[3]);
        std::string format = argv[4];
        std::string filename = (argc >= 6) ? argv[5] : "output." + format;
    
        Graph g(0);
    
        if (type == "complete") g = GraphGenerator::generateComplete(n);
        else if (type == "cycle") g = GraphGenerator::generateCycle(n);
        else if (type == "tree") g = GraphGenerator::generateTree(n);
        else {
            std::cerr << "Unknown graph type: " << type << std::endl;
            return 1;
        }
    
        try {
            if (format == "dot") {
                GraphVizSerializer serializer;
                serializer.save(g, filename);
                std::cout << "Graph saved to " << filename << " (GraphViz format)" << std::endl;
            } else if (format == "edges") {
                EdgesSerializer serializer;
                serializer.save(g, filename);
                std::cout << "Graph saved to " << filename << " (Edges format)" << std::endl;
            } else if (format == "gml") {  // <-- ДОБАВЛЕНО
                GmlSerializer serializer;
                serializer.save(g, filename);
                std::cout << "Graph saved to " << filename << " (GML format)" << std::endl;
            } else {
                std::cerr << "Unknown format: " << format << std::endl;
                return 1;
            }
        } catch (const std::exception& e) {
            std::cerr << "Error: " << e.what() << std::endl;
            return 1;
        }
    }
    else if (command == "help") {
        printUsage();
    } else {
        printUsage();
    }
    
    return 0;
}