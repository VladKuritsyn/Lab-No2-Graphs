#ifndef DIMACS_PARSER_H
#define DIMACS_PARSER_H

#include "Parser.h"

class DimacsParser : public GraphParser {
public:
    Graph parse(const std::string& filename) override;
    Graph parseFromString(const std::string& data) override;
    
private:
    void parseProblemLine(const std::string& line, int& vertices, int& edges);
    void parseEdgeLine(const std::string& line, Graph& g);
};

#endif // DIMACS_PARSER_H