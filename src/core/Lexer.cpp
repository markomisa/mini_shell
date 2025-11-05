#include "core/Lexer.h"
#include <vector>
#include <string>
#include <cctype>

static inline bool is_space(char c) {
    return std::isspace(static_cast<unsigned char>(c)) != 0;
}

std::vector<std::string> Lexer::tokenize(const std::string& line) const {
    std::vector<std::string> tok;
    const std::size_t n = line.size();
    std::size_t i = 0;

    while (i < n) {
        while (i < n && is_space(line[i])) ++i;
        if (i >= n) break;

        char c = line[i];

        // single/double char operators
        if (c == '|') { tok.emplace_back("|"); ++i; continue; }
        if (c == '<') { tok.emplace_back("<"); ++i; continue; }
        if (c == '>') {
            if (i + 1 < n && line[i + 1] == '>') { tok.emplace_back(">>"); i += 2; }
            else { tok.emplace_back(">"); ++i; }
            continue;
        }

        // quoted string (keep quotes in token)
        if (c == '"') {
            std::size_t j = i + 1;
            while (j < n && line[j] != '"') ++j;
            if (j < n) {
                tok.emplace_back(line.substr(i, j - i + 1));
                i = j + 1;
            } else {
                tok.emplace_back(line.substr(i));
                i = n;
            }
            continue;
        }

        // bare word
        std::size_t start = i;
        while (i < n) {
            char ch = line[i];
            if (is_space(ch) || ch == '|' || ch == '<' || ch == '>' || ch == '"') break;
            ++i;
        }
        tok.emplace_back(line.substr(start, i - start));
    }

    return tok;
}
