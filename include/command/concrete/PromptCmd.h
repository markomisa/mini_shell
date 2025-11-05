#ifndef PROPMPTCMD_H
#define PROPMPTCMD_H

#include "command/Command.h"

class PromptCmd : public Command {
public:
    int execute(Data &d) override;
};

#endif // DATECMD_H
