#ifndef PLANER_H
#define PLANER_H

#include <string>

struct CommandUnit;  // forward-declared; must define elsewhere
struct Plan;         // forward-declared; must define elsewhere

class Planer {
public:
    // Build a Plan from a parsed CommandUnit:
    // - normalizes content fields (p.norm)
    // - selects input/output intents (no validation, no I/O)
    Plan makePlan (const CommandUnit& u) const noexcept;

private:
    // --- helpers (no I/O, no validation) ---
    void normalize(const CommandUnit& u, Plan& p) const noexcept;

    struct SourceCandidates {
        bool allowArgQuoted   = false;  // whether ArgQuoted is legal for this cmd
        bool hasQuotedPayload = false;  // whether a quoted payload exists (after normalize)
        bool hasFileCandidate = false;  // whether a leading filename is present/allowed
        std::string fileCandidate;      // the filename if present
    };

    void computeSourceCandidates(const CommandUnit& u, const Plan& p,
                                 SourceCandidates& sc) const noexcept;

    void chooseInputIntent(const CommandUnit& u, const SourceCandidates& sc,
                           Plan& p) const noexcept;

    void chooseOutputIntent(const CommandUnit& u, Plan& p) const noexcept;

    // Fixed map: command name -> InputPref
    static int /*InputPref*/ mapPref(std::string_view name) noexcept;
};

#endif