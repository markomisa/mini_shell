#ifndef TRUNCATECMD_H
#define TRUNCATECMD_H

#include "command/Command.h"

class TruncateCmd : public Command {
public:
    int execute(Data &d) override;
};

#endif // DATECMD_H
