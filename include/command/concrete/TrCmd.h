#ifndef TRCMD_H
#define TRCMD_H

#include "command/Command.h"

class TrCmd : public Command {
public:
    int execute(Data &d) override;
};

#endif // DATECMD_H
