#include "command/concrete/EchoCmd.h"
#include <iostream>
#include <string>

int EchoCmd::execute(Data &d) {
    return d.out.writeAll(d.norm.rawString) ? 0 : 1;
}