#ifndef TOUCHCMD_H
#define TOUCHCMD_H

#include "command/Command.h"

class TouchCmd : public Command {
public:
    int execute(Data &d) override;
};

#endif // TOUCHCMD_H
