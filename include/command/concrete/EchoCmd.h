#ifndef ECHOCMD_H
#define ECHOCMD_H

#include "command/Command.h"

class EchoCmd : public Command {
public:
    int execute(Data &d) override;
};

#endif // ECHOCMD_H
