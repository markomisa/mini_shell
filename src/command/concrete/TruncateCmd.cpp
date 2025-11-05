#include "command/concrete/TruncateCmd.h"
#include <fstream>

int TruncateCmd::execute(Data& d) {
    int rc = 0;
    for (const auto& path : d.norm.operands) {
        std::ofstream f(path, std::ios::binary | std::ios::trunc); // create or empty
        if (!f) rc = 1;
    }
    return rc;
}
