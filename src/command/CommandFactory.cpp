#include "command/CommandFactory.h"
#include "command/concrete/EchoCmd.h"
#include "command/concrete/TimeCmd.h"
#include "command/concrete/DateCmd.h"
#include "command/concrete/TouchCmd.h"
#include "command/concrete/WcCmd.h"
#include "command/concrete/TrCmd.h"
#include "command/concrete/PromptCmd.h"
#include "command/concrete/TruncateCmd.h"
#include "command/concrete/BatchCmd.h"
#include "command/concrete/RmCmd.h"
#include "command/concrete/HeadCmd.h"

#include <memory>

using namespace std;

unique_ptr<Command> CommandFactory::create(const string& name) const
{
    if (name == "echo")  return make_unique<EchoCmd>();
    if (name == "time")  return make_unique<TimeCmd>();
    if (name == "date")  return make_unique<DateCmd>();
    if (name == "touch") return make_unique<TouchCmd>();
    if (name == "wc")    return make_unique<WcCmd>();
    if (name == "tr")    return make_unique<TrCmd>();
    if (name == "prompt")    return make_unique<PromptCmd>();
    if (name == "truncate")    return make_unique<TruncateCmd>();
    if (name == "batch")    return make_unique<BatchCmd>(new Lexer(), new Parser(), new Orchestrator());
    if (name == "rm")    return make_unique<RmCmd>();
    if (name == "head")    return make_unique<HeadCmd>();
    return nullptr;
}
