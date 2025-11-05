#ifndef LEXER_H
#define LEXER_H

#include <string>
#include <vector>

class Lexer {
public:
    std::vector<std::string> tokenize(const std::string& line) const;
};

#endif // LEXER_H
