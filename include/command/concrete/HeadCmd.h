#ifndef HEADCMD_H
#define HEADCMD_H

#include "command/Command.h"

class HeadCmd : public Command {
public:
    int execute(Data &d) override;
};

#endif // DATECMD_H
