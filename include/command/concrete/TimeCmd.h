#ifndef TIMECMD_H
#define TIMECMD_H

#include "command/Command.h"

class TimeCmd : public Command {
public:
    int execute(Data &d) override;
};

#endif // TIMECMD_H
