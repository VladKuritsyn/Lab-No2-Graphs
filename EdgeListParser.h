#ifndef EDGE_LIST_PARSER_H
#define EDGE_LIST_PARSER_H

#include "Parser.h"

class EdgeListParser : public GraphParser {
public:
    Graph parse(const std::string& filename) override;
    Graph parseFromString(const std::string& data) override;
    
private:
    void parseEdge(const std::string& line, Graph& g);
};

#endif // EDGE_LIST_PARSER_H