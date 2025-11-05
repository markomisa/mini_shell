#include "command/concrete/PromptCmd.h"
#include "core/Interpreter.h"

int PromptCmd::execute(Data& d) {
    Interpreter::Instance()->setPrompt(d.norm.rawString);
    return 0;
}
