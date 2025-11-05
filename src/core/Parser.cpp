#include "core/Parser.h"
#include <stdexcept>
#include <cctype>

static bool isQuoted(const std::string& t) {
    return t.size() >= 2 && t.front() == '"' && t.back() == '"';
}
static std::string unquote(const std::string& t) {
    return isQuoted(t) ? t.substr(1, t.size() - 2) : t;
}
static bool isHeadN(const std::string& t, int& outN) {
    if (t.size() >= 3 && t[0] == '-' && t[1] == 'n') {
        const std::string digits = t.substr(2);
        if (digits.size() >= 1 && digits.size() <= 5) {
            for (char ch : digits) if (!std::isdigit(static_cast<unsigned char>(ch))) return false;
            outN = std::stoi(digits);
            return true;
        }
    }
    return false;
}

CommandUnit Parser::parseUnit(const std::vector<std::string>& tokens) {
    CommandUnit u{};
    if (tokens.empty()) return u;

    u.name = tokens[0];
    u.pipedIn = false;
    u.pipedOut = false;

    std::size_t i = 1;
    while (i < tokens.size()) {
        const std::string& t = tokens[i];

        if (t == "<") {
            if (i + 1 >= tokens.size()) throw std::runtime_error("syntax: < requires a file");
            u.redir.inFile = tokens[i + 1];
            i += 2; continue;
        }
        if (t == ">>") {
            if (i + 1 >= tokens.size()) throw std::runtime_error("syntax: >> requires a file");
            u.redir.outFile = tokens[i + 1];
            u.redir.append = true;
            i += 2; continue;
        }
        if (t == ">") {
            if (i + 1 >= tokens.size()) throw std::runtime_error("syntax: > requires a file");
            u.redir.outFile = tokens[i + 1];
            u.redir.append = false;
            i += 2; continue;
        }

        if (!t.empty() && t[0] == '-') {
            if (t == "-w") { u.opts.w = true;  u.opts.c = false; }
            else if (t == "-c") { u.opts.c = true; u.opts.w = false; }
            else {
                int nVal = -1;
                if (isHeadN(t, nVal)) u.opts.n = nVal;
            }
            ++i; continue;
        }

        Arg a{};
        a.quoted = isQuoted(t);
        a.text   = unquote(t);
        u.args.push_back(std::move(a));
        ++i;
    }

    return u;
}

std::vector<CommandUnit> Parser::parsePipeline(const std::vector<std::string>& tokens) {
    // split by '|'
    std::vector<std::vector<std::string>> segs;
    segs.emplace_back();
    for (const auto& t : tokens) {
        if (t == "|") {
            if (segs.back().empty()) throw std::runtime_error("syntax: empty pipeline segment");
            segs.emplace_back();
        } else {
            segs.back().push_back(t);
        }
    }
    if (segs.back().empty()) throw std::runtime_error("syntax: empty pipeline segment");

    // parse each segment
    std::vector<CommandUnit> units;
    units.reserve(segs.size());
    for (auto& s : segs) units.push_back(parseUnit(s));

    // set flags
    const std::size_t N = units.size();
    if (N == 1) return units;
    for (std::size_t i = 0; i < N; ++i) {
        units[i].pipedIn  = (i != 0);
        units[i].pipedOut = (i + 1 != N);
    }
    return units;
}
