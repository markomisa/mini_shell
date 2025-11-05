#include "core/Orchestrator.h"
#include "stream/StringStream.h"
#include "command/concrete/BatchCmd.h"

int Orchestrator::runCommandUnit(CommandUnit& unit) {
    Plan plan = planer_->makePlan(unit);

    BoundIO bound;
    if (!binder_->bindIO(plan, bound, nullptr)) {
        std::cerr << unit.name << ": I/O setup failed\n";
        return 1;
    }

    return executeUnit(bound, plan, unit);
}


int Orchestrator::runPipeline(const std::vector<CommandUnit>& units) {
    if (units.empty()) return 0;
    const std::size_t N = units.size();

    // plans
    std::vector<Plan> plans;
    plans.reserve(N);
    for (const auto& u : units) plans.push_back(planer_->makePlan(u));

    // pipes
    std::vector<std::unique_ptr<StringStream>> pipes;
    if (N > 1) {
        pipes.reserve(N - 1);
        for (std::size_t i = 0; i + 1 < N; ++i)
            pipes.push_back(std::make_unique<StringStream>());
    }

    // run
    for (std::size_t i = 0; i < N; ++i) {
        PipeEnds pe{
            .in  = (i ? pipes[i - 1].get() : nullptr),
            .out = (i + 1 < N ? pipes[i].get() : nullptr)
        };

        BoundIO io{};
        if (!binder_->bindIO(plans[i], io, &pe)) {
            std::cerr << units[i].name << ": I/O setup failed\n";
            return 1;
        }

        int rc = executeUnit(io, plans[i], units[i]);
        if (rc != 0) return rc;
    }

    return 0;
}


int Orchestrator::executeUnit(const BoundIO& io, const Plan& plan, const CommandUnit& unit) noexcept {
    if (!io.out) {
        std::cerr << unit.name << ": internal error: no output stream\n";
        return 1;
    }

    auto cmd = fact_->create(unit.name);
    if (!cmd) {
        std::cerr << "Unknown command: " << unit.name << "\n";
        return 127;
    }
    // >>> NEW: let BatchCmd inherit batch-level redirection (Append/Overwrite)
    // if (auto* b = dynamic_cast<BatchCmd*>(cmd.get())) {
    //     if (plan.outIntent == OutputIntent::Append && plan.outPath) {
    //         b->setInheritedOutput(plan.outPath, /*append=*/true);
    //     } else if (plan.outIntent == OutputIntent::Overwrite && plan.outPath) {
    //         b->setInheritedOutput(plan.outPath, /*append=*/false);
    //     } else {
    //         b->setInheritedOutput(std::nullopt, false);
    //     }
    // }
    // <<<
    Data d{ plan.norm, plan.opts, io.in, *io.out };
    return cmd->execute(d);
}


