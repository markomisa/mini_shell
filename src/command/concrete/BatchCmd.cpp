#include "command/concrete/BatchCmd.h"
#include <string>
#include <algorithm>
#include <cctype>

// BatchCmd.cpp
int BatchCmd::execute(Data& d) {
    std::string script;
    if (!d.in || !d.in->readAll(script)) return 1;

    // normalize CRLF -> LF
    for (char& ch : script) if (ch == '\r') ch = '\n';

    auto trim = [](std::string& s){
        auto notsp = [](unsigned char c){ return !std::isspace(c); };
        s.erase(s.begin(), std::find_if(s.begin(), s.end(), notsp));
        s.erase(std::find_if(s.rbegin(), s.rend(), notsp).base(), s.end());
    };

    int last_rc = 0;

    // split by '\n' without allocating a vector of lines
    std::size_t pos = 0;
    while (pos <= script.size()) {
        std::size_t nl = script.find('\n', pos);
        std::string line = script.substr(
            pos, (nl == std::string::npos ? script.size() : nl) - pos
        );
        trim(line);
        if (!line.empty()) {
            auto tokens = lex_->tokenize(line);
            if (!tokens.empty()) {
                const bool hasPipe =
                    std::find(tokens.begin(), tokens.end(), std::string("|")) != tokens.end();

                if (hasPipe) {
                    auto units = parser_->parsePipeline(tokens);
                    last_rc = orch_->runPipeline(units);
                } else {
                    auto unit = parser_->parseUnit(tokens);
                    last_rc = orch_->runCommandUnit(unit);
                }
            }
        }
        if (nl == std::string::npos) break;
        pos = nl + 1;
    }

    return last_rc;
}
