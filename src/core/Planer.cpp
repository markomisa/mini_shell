// Planer.cpp
#include "core/Planer.h"

// Include your real type definitions for CommandUnit/Plan/enums here:
#include "core/Types.h"  // defines CommandUnit, Arg, redirections, piped flags, etc.

#include <cctype>
#include <string_view>

// Helper: map command to InputPref without depending on external globals
static int INPUTPREF_STRING  = static_cast<int>(InputPref::String);
static int INPUTPREF_STREAM  = static_cast<int>(InputPref::Stream);
static int INPUTPREF_NOARG   = static_cast<int>(InputPref::NoArg);

int Planer::mapPref(std::string_view name) noexcept {
    if (name == "echo" || name == "prompt") return INPUTPREF_STRING;
    if (name == "time" || name == "date" || name == "touch" || name == "rm" || name == "truncate")
        return INPUTPREF_NOARG;
    // wc, head, batch, tr (default to Stream)
    return INPUTPREF_STREAM;
}

Plan Planer::makePlan(const CommandUnit& u) const noexcept {
    Plan p{};
    p.pref = static_cast<InputPref>(mapPref(u.name));
    p.opts = u.opts;

    // 1) Fill content fields (rawString, trWhat/trWith, operands)
    normalize(u, p);

    // 2) Build candidates (command-aware)
    SourceCandidates sc{};
    computeSourceCandidates(u, p, sc);

    // 3) Choose input intent (precedence only; validation runs elsewhere)
    chooseInputIntent(u, sc, p);

    // 4) Choose output intent (precedence only)
    chooseOutputIntent(u, p);

    return p;
}

void Planer::normalize(const CommandUnit& u, Plan& p) const noexcept {
    p.norm = Normalized{}; // reset normalized fields

    const std::string& cmd = u.name;
    const std::size_t sz = u.args.size();

    if (cmd == "echo" || cmd == "wc" || cmd == "head" || cmd == "batch" || cmd == "prompt") {
        // First quoted arg (if any) is inline payload
        for (std::size_t i = 0; i < sz; ++i) {
            if (u.args[i].quoted) { p.norm.rawString = u.args[i].text; break; }
        }
        // headCount is parsed from options elsewhere; leave default here (-1)
        return;
    }

    if (cmd == "tr") {
        // Inline-payload shape: "PAYLOAD" "what" "with"
        if (sz >= 3 && u.args[0].quoted && u.args[1].quoted && u.args[2].quoted) {
            p.norm.rawString = u.args[0].text;  // payload
            p.norm.trWhat    = u.args[1].text;
            p.norm.trWith    = u.args[2].text;
            return;
        }
        // Otherwise: [optional file] "what" ["with"]
        std::size_t i = 0;
        if (i < sz && !u.args[i].quoted) ++i;                    // skip filename token if present
        if (i < sz && u.args[i].quoted) { p.norm.trWhat = u.args[i].text; ++i; }
        if (i < sz && u.args[i].quoted) { p.norm.trWith = u.args[i].text; ++i; }
        return;
    }

    if (cmd == "touch" || cmd == "rm" || cmd == "truncate") {
        // All unquoted tokens are operands (not an input source)
        for (std::size_t i = 0; i < sz; ++i) {
            if (!u.args[i].quoted) p.norm.operands.push_back(u.args[i].text);
        }
        return;
    }

    // time/date or unknown built-ins: nothing to normalize
}

void Planer::computeSourceCandidates(const CommandUnit& u, const Plan& p,
                                     SourceCandidates& sc) const noexcept {
    const std::string& cmd = u.name;
    const std::size_t sz = u.args.size();

    if (cmd == "echo" || cmd == "wc" || cmd == "head" || cmd == "batch" || cmd == "prompt") {
        sc.allowArgQuoted   = true;
        sc.hasQuotedPayload = !p.norm.rawString.empty();

        if (cmd != "prompt") {
            for (std::size_t i = 0; i < sz; ++i) {
                if (!u.args[i].quoted) { sc.hasFileCandidate = true; sc.fileCandidate = u.args[i].text; break; }
            }
        }
        return;
    }

    if (cmd == "tr") {
        const bool trInline = (sz >= 3 && u.args[0].quoted && u.args[1].quoted && u.args[2].quoted);
        sc.allowArgQuoted   = trInline;                 // ArgQuoted only in inline-payload form
        sc.hasQuotedPayload = trInline;

        if (!trInline && sz > 0 && !u.args[0].quoted) {
            sc.hasFileCandidate = true;                 // file mode: first token unquoted
            sc.fileCandidate    = u.args[0].text;
        }
        return;
    }

    // NoArg commands: no candidates
}

void Planer::chooseInputIntent(const CommandUnit& u, const SourceCandidates& sc,
                               Plan& p) const noexcept {
    if (u.pipedIn) {
        p.inIntent = InputIntent::PipeIn;
        return;
    }
    if (u.redir.inFile) {
        p.inIntent = InputIntent::InRedirect;
        p.inPath   = u.redir.inFile;
        return;
    }
    if (sc.hasFileCandidate) {
        p.inIntent = InputIntent::ArgUnquoted;
        p.inPath   = sc.fileCandidate;
        return;
    }
    if (sc.allowArgQuoted && sc.hasQuotedPayload) {
        p.inIntent = InputIntent::ArgQuoted; // payload already in p.norm.rawString
        return;
    }
    p.inIntent = InputIntent::Console;
}

void Planer::chooseOutputIntent(const CommandUnit& u, Plan& p) const noexcept {
    if (u.pipedOut) {
        p.outIntent = OutputIntent::PipeOut;
        return;
    }
    if (u.redir.append && u.redir.outFile) {
        p.outIntent = OutputIntent::Append;
        p.outPath   = u.redir.outFile;
        return;
    }
    if (u.redir.outFile) {
        p.outIntent = OutputIntent::Overwrite;
        p.outPath   = u.redir.outFile;
        return;
    }
    p.outIntent = OutputIntent::Console;
}
