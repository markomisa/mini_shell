#ifndef ORCHESTRATOR_H
#define ORCHESTRATOR_H

#include "core/Types.h"
#include <vector>
#include <unordered_map>
#include "command/CommandFactory.h"
#include "command/Command.h"
#include "core/Planer.h"
#include "core/Binder.h"
#include "core/Interpreter.h"

class Orchestrator
{
public:
    int runCommandUnit(CommandUnit &unit);
    int runPipeline(const std::vector<CommandUnit> &units);

    Orchestrator(): planer_(new Planer), fact_(new CommandFactory()){}
    ~Orchestrator() = default;

private:
    Binder *binder_;
    Planer *planer_;
    CommandFactory *fact_;
    int executeUnit(const BoundIO& io, const Plan& p, const CommandUnit &unit) noexcept;
};


#endif