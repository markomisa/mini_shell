#ifndef PARSER_H
#define PARSER_H

#include <vector>
#include <string>
#include "core/Types.h"

class Parser {
public:
    static CommandUnit parseUnit(const std::vector<std::string>& tokens);
    static std::vector<CommandUnit> parsePipeline(const std::vector<std::string>& tokens);
};


#endif // PARSER_H
