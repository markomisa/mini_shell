#ifndef DATECMD_H
#define DATECMD_H

#include "command/Command.h"

class DateCmd : public Command {
public:
    int execute(Data &d) override;
};

#endif // DATECMD_H
