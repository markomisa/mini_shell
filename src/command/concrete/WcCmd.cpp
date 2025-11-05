#include "command/concrete/WcCmd.h"
#include <fstream>
#include <sstream>

static std::size_t countWords(const std::string &s) {
    bool in = false;
    std::size_t cnt = 0;
    for (unsigned char ch : s) {
        if (std::isspace(ch)) {
            in = false;
        } else {
            if (!in) { ++cnt; in = true; }
        }
    }
    return cnt;
}

int WcCmd::execute(Data &d) {
    std::string payload;
    if (d.in) {
        if (!d.in->readAll(payload)) return 1;
    }
    // decide mode: -c chars, else words (default)
    bool chars = d.opts.c;
    if (!d.opts.c && !d.opts.w) chars = false; // default to words

    std::string out = chars
        ? std::to_string(payload.size())
        : std::to_string(countWords(payload));

    return d.out.writeAll(out) ? 0 : 1;
}