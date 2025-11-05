#ifndef COMMAND_H
#define COMMAND_H

#include "core/Types.h"
#include "core/Orchestrator.h"

class Command{
public:
    virtual ~Command() = default;
    Command() = default;

protected:
    friend class Orchestrator;
    virtual int execute(Data& d) = 0;
};

#endif // COMMAND_H
