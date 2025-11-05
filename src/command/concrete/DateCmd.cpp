#include "command/concrete/DateCmd.h"
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>

static std::string fmt_date_YYYYMMDD() {
    using clock = std::chrono::system_clock;
    std::time_t t = clock::to_time_t(clock::now());
    std::tm tm{};
    #if defined(_WIN32)
        localtime_s(&tm, &t);
    #else
        localtime_r(&t, &tm);
    #endif
    std::ostringstream os;
    os << std::put_time(&tm, "%Y-%m-%d");
    return os.str();
}

int DateCmd::execute(Data &d) {
    return d.out.writeAll(fmt_date_YYYYMMDD()) ? 0 : 1;
}
