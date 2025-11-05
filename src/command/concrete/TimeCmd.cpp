#include "command/concrete/TimeCmd.h"
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>

static std::string fmt_time_HHMMSS() {
    using clock = std::chrono::system_clock;
    std::time_t t = clock::to_time_t(clock::now());
    std::tm tm{};
#if defined(_WIN32)
    localtime_s(&tm, &t);
#else
    localtime_r(&t, &tm);
#endif
    std::ostringstream os;
    os << std::put_time(&tm, "%H:%M:%S");
    return os.str();
}

int TimeCmd::execute(Data &d) {
    return d.out.writeAll(fmt_time_HHMMSS()) ? 0 : 1;
}
