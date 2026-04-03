#ifndef PARSER_H
#define PARSER_H

#include "Graph.h"
#include <string>
#include <fstream>
#include <sstream>
#include <stdexcept>

// Базовый класс для всех парсеров
class GraphParser {
public:
    virtual ~GraphParser() = default;
    virtual Graph parse(const std::string& filename) = 0;
    virtual Graph parseFromString(const std::string& data) = 0;
};

#endif // PARSER_H