#ifndef TYPES_H
#define TYPES_H

#include <string>
#include <vector>
#include <optional>
#include <unordered_map>
#include "stream/StringStream.h"
// Forward declarations to avoid heavy includes here.
// (Pointers/refs are OK with incomplete types.)
class InStream;
class OutStream;

struct OptionSet{
    bool w{false};
    bool c{false};
    int n{-1};
};
// Option flags for commands (e.g., wc: -w, -c; head: -n####).
// Kept by value in Plan, so include the real definition.
// -----------------------------
// Post-parse core data shapes
// -----------------------------

// One token-like argument with quote info.
struct Arg {
    std::string text;
    bool quoted{false};
};

//PARSER
// One command in the line (a pipeline "unit") produced by the parser.
struct CommandUnit {
    std::string name;
    OptionSet opts;                      // parsed options for this unit
    std::vector<Arg> args;                // at most one positional (spec’s single-arg rule for now)

    struct Redirect {
        std::optional<std::string> inFile;   // from '< file'
        std::optional<std::string> outFile;  // from '> file' or '>> file'
        bool append{false};                  // true if '>>'
    } redir;

    bool pipedIn{false};    // there was a '|' before this unit
    bool pipedOut{false};   // there is a '|' after this unit
};

// ---------- Already in Types.h (use exactly these) ----------

// What the command prefers to consume.
enum class InputPref { String, Stream, NoArg };

// Where the input should come from (planner’s decision).
enum class InputIntent  { PipeIn, InRedirect, ArgQuoted, ArgUnquoted, Console };

// Where the output should go (planner’s decision).
enum class OutputIntent { PipeOut, Append, Overwrite, Console };

// Per-unit normalized params (you already defined fields here).
struct Normalized {
    std::string rawString;
    std::vector<std::string> operands;
    int  headCount{-1};
    std::string trWhat;
    std::optional<std::string> trWith;
};

inline std::unordered_map<std::string, InputPref> kCmdInputPref = {
    // Phase 1 (your initial built-ins)
    {"echo",     InputPref::String},  // uses a single text payload (arg or console/file materialized)
    {"time",     InputPref::NoArg},   // ignores stdin
    {"date",     InputPref::NoArg},   // ignores stdin
    {"touch",    InputPref::NoArg},   // ignores stdin, needs filename operand
    {"wc",       InputPref::Stream},  // reads a stream (console/file/pipe)

    // Phase 2+ (from public spec/tests you mentioned)
    {"tr",       InputPref::Stream},  // transforms input stream; patterns from args
    {"head",     InputPref::Stream},  // reads first N lines/chars from stream
    {"batch",    InputPref::Stream},  // reads commands from stream
    {"rm",       InputPref::NoArg},   // ignores stdin, needs filename operand
    {"truncate", InputPref::NoArg},   // ignores stdin, needs filename operand
    {"prompt",   InputPref::String}   // uses quoted string arg; no stdin capture
};

// Flags/options per unit (you already have this).

// The per-unit plan (decision-only; no open handles).
struct Plan {
    InputPref     pref{InputPref::Stream};
    InputIntent   inIntent{InputIntent::Console};
    std::optional<std::string> inPath;
    std::optional<std::string> outPath;
    OutputIntent  outIntent{OutputIntent::Console};
    OptionSet     opts{};
    Normalized    norm{};
};

// The bundle the command receives at execute-time.
struct Data {
    const Normalized& norm;
    const OptionSet&  opts;
    InStream*         in;   // may be nullptr
    OutStream&        out;  // always valid
};

// Owned bindings for one stage, built from a Plan.
// Exposes non-owning endpoints (in/out) to pass into Data.
struct BoundIO {
    InStream*  in  = nullptr;  // non-owning, may be nullptr
    OutStream* out = nullptr;  // non-owning, must be set on success

    // Owned resources created during binding:
    std::unique_ptr<InStream>   inOwned;   // e.g., FileIn
    std::unique_ptr<OutStream>  outOwned;  // e.g., FileOut
    std::unique_ptr<StringStream> scratch; // e.g., quoted arg or console-capture buffer
};

// (for pipelines later; not used in runUnit)
struct PipeEnds {
    StringStream* in  = nullptr; // previous stage output (as input)
    StringStream* out = nullptr; // this stage output (to next)
};
    
#endif