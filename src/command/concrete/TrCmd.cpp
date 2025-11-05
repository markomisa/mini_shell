#include "command/concrete/TrCmd.h"
#include <string>
#include <optional>

static std::string tr_replace(std::string_view s,
                              std::string_view what,
                              const std::optional<std::string>& withOpt)
{
    if (what.empty()) return std::string(s); // nothing to do

    std::string out;
    out.reserve(s.size());
    std::size_t pos = 0;

    while (true) {
        std::size_t found = std::string_view{s}.substr(pos).find(what);
        if (found == std::string::npos) {
            out.append(s.data() + pos, s.size() - pos);
            break;
        }
        found += pos;
        out.append(s.data() + pos, found - pos);
        if (withOpt) out.append(*withOpt); // replace
        // else: delete (append nothing)
        pos = found + what.size();
    }
    return out;
}

int TrCmd::execute(Data& d) {
    std::string payload;
    if (d.in && !d.in->readAll(payload)) return 1;

    const std::string& what = d.norm.trWhat;
    const std::optional<std::string>& with = d.norm.trWith;

    const std::string out = tr_replace(payload, what, with);
    return d.out.writeAll(out) ? 0 : 1;
}
