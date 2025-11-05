#include "command/concrete/HeadCmd.h"
#include <string>

static std::string first_n_lines(const std::string& s, int n) {
    if (n <= 0) return {};
    std::size_t lines = 0;
    std::size_t end   = 0;

    for (std::size_t i = 0; i < s.size(); ++i) {
        if (s[i] == '\n') {
            ++lines;
            if (lines >= static_cast<std::size_t>(n)) { end = i + 1; break; }
        }
    }
    if (lines < static_cast<std::size_t>(n)) end = s.size(); // include final partial line
    return s.substr(0, end);
}

int HeadCmd::execute(Data& d) {
    // binder guarantees d.in for Stream-pref commands, but guard anyway
    std::string payload;
    if (d.in && !d.in->readAll(payload)) return 1;

    const int n = d.opts.n;               // parser should have set -n#####
    if (n < 0) return 1;                  // invalid per spec

    const std::string out = first_n_lines(payload, n);
    return d.out.writeAll(out) ? 0 : 1;
}
