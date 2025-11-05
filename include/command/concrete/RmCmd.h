#ifndef RMCMD_H
#define RMCMD_H

#include "command/Command.h"

class RmCmd : public Command {
public:
    int execute(Data &d) override;
};

#endif // DATECMD_H
