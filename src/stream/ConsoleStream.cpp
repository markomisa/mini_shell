#include "stream/ConsoleStream.h"
#include <iostream>
#include <sstream>

bool ConsoleIn::good() const {
    return static_cast<bool>(std::cin);
}

bool ConsoleIn::readAll(std::string& out) {
    std::string line;
    while (true) {
        if (!std::getline(std::cin, line)) {
            // real EOF (e.g., Ctrl-D) — treat as end; error only if stream is bad
            return std::cin.good() || std::cin.eof();
        }
        // handle CRLF terminals
        if (!line.empty() && line.back() == '\r') line.pop_back();

        if (line == "EOF") break;        // stop on sentinel (do not include it)
        out += line;
        out.push_back('\n');             // preserve user-entered newlines
    }
    return true;
}

bool ConsoleOut::good() const {
    return static_cast<bool>(std::cout);
}

bool ConsoleOut::writeAll(const std::string& s) {
    std::cout.write(s.data(), static_cast<std::streamsize>(s.size())) << std::endl;
    return static_cast<bool>(std::cout);
}

void ConsoleOut::flush() {
    std::cout.flush();
}
