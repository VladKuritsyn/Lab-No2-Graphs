#ifndef MATRIX_PARSER_H
#define MATRIX_PARSER_H

#include "Parser.h"

class MatrixParser : public GraphParser {
public:
    Graph parse(const std::string& filename) override;
    Graph parseFromString(const std::string& data) override;
    
private:
    std::vector<std::vector<int>> parseMatrix(const std::string& data);
};

#endif // MATRIX_PARSER_H