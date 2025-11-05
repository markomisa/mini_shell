#include "command/concrete/RmCmd.h"
#include <filesystem>

int RmCmd::execute(Data& d) {
    namespace fs = std::filesystem;
    int rc = 0;
    for (const auto& path : d.norm.operands) {
        std::error_code ec;
        bool removed = fs::remove(path, ec);
        if (ec || !removed) rc = 1; // silent failure per minimal spec
    }
    return rc;
}
