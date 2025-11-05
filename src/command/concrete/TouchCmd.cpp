#include "command/concrete/TouchCmd.h"
#include <filesystem>
#include <fstream>

int TouchCmd::execute(Data &d) {
    namespace fs = std::filesystem;
    int rc = 0;
    for (const auto &path : d.norm.operands) {
        if (fs::exists(path)) {
            (void)d.out.writeAll("Greška! Fajl već postoji!");
            rc = 1;
            continue;
        }
        std::ofstream f(path, std::ios::binary);
        if (!f) rc = 1;
    }
    return rc;
}
