#ifndef WCCMD_H
#define WCCMD_H

#include "command/Command.h"

class WcCmd : public Command {
public:
    int execute(Data &d) override;
};

#endif // WCCMD_H
