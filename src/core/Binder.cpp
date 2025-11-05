#include "core/Binder.h"
#include "core/Types.h"
#include "stream/FileStream.h"
#include "stream/ConsoleStream.h"
#include "stream/StringStream.h"

bool Binder::bindIO(Plan& p, BoundIO& io, const PipeEnds* pipes) noexcept {
    // reset holders
    io.in = nullptr;
    io.out = nullptr;
    io.inOwned.reset();
    io.outOwned.reset();
    io.scratch.reset();

    const bool wantsStream = (p.pref == InputPref::Stream);
    const bool wantsString = (p.pref == InputPref::String);

    // -------- tiny helpers --------
// NOTE: This version assumes your types are:
//   struct InStream { virtual ~InStream() = default; /*...*/ };
//   struct OutStream { virtual ~OutStream() = default; /*...*/ };
//   struct FileIn    : InStream { bool open(const std::string&); bool readAll(std::string&); bool good() const; void close(); };
//   struct FileOut   : OutStream{ bool openTrunc(const std::string&); bool openAppend(const std::string&); bool writeAll(const std::string&); bool good() const; void flush(); void close(); };
//   struct ConsoleIn : InStream { bool readAll(std::string&); bool good() const; };
//   struct ConsoleOut: OutStream{ bool writeAll(const std::string&); bool good() const; void flush(); };
//   struct StringStream : InStream, OutStream { bool readAll(std::string&); bool writeAll(const std::string&); std::string take(); /*...*/ };
//
// And BoundIO has:
//   InStream*  in{};
//   OutStream* out{};
//   std::unique_ptr<InStream>  inOwned;
//   std::unique_ptr<OutStream> outOwned;
//   std::unique_ptr<StringStream> scratch; // for ArgQuoted etc.


// -------- tiny helpers (fixed: use release() to upcast unique_ptr<Derived> -> unique_ptr<Base>) --------
auto makeFileIn = [&](const std::string& path) -> bool {
    auto f = std::make_unique<FileIn>();
    if (!f->open(path) || !f->good()) return false;
    io.in = f.get();
    io.inOwned.reset(f.release());                 // upcast: unique_ptr<FileIn> -> unique_ptr<InStream>
    return true;
};

auto slurpFile = [&](const std::string& path, std::string& out) -> bool {
    FileIn f;
    if (!f.open(path) || !f.good()) return false;
    return f.readAll(out);
};

auto makeConsoleIn = [&]() -> bool {
    auto c = std::make_unique<ConsoleIn>();
    io.in = c.get();
    io.inOwned.reset(c.release());                 // upcast to unique_ptr<InStream>
    return true;
};

auto slurpConsole = [&](std::string& out) -> bool {
    ConsoleIn c;
    bool ok = c.readAll(out);
    std::cin.clear();
    return ok;
};

auto makeStringIn = [&](const std::string& s) -> bool {
    auto ss = std::make_unique<StringStream>(s);
    io.in = static_cast<InStream*>(ss.get());      // StringStream implements InStream
    io.scratch = std::move(ss);                    // keep ownership separately
    return true;
};

auto makePipeIn = [&]() -> bool {
    if (!pipes || !pipes->in) return false;
    if (wantsStream) {
        io.in = static_cast<InStream*>(pipes->in); // borrow upstream StringStream as InStream
        return true;
    }
    if (wantsString) {
        p.norm.rawString = pipes->in->take();
        return true;
    }
    return true; // NoArg: ignore
};

auto makeFileOut = [&](const std::string& path, bool append) -> bool {
    auto f = std::make_unique<FileOut>();
    bool ok = append ? f->openAppend(path) : f->openTrunc(path);
    if (!ok || !f->good()) return false;
    io.out = f.get();
    io.outOwned.reset(f.release());                // upcast: unique_ptr<FileOut> -> unique_ptr<OutStream>
    return true;
};

auto makeConsoleOut = [&]() -> bool {
    auto c = std::make_unique<ConsoleOut>();
    io.out = c.get();
    io.outOwned.reset(c.release());                // upcast to unique_ptr<OutStream>
    return true;
};

auto makePipeOut = [&]() -> bool {
    if (!pipes || !pipes->out) return false;
    io.out = static_cast<OutStream*>(pipes->out);  // borrow downstream StringStream as OutStream
    return true;
};


    // -------- INPUT --------
    switch (p.inIntent) {
        case InputIntent::PipeIn:
            if (!makePipeIn()) return false;
            break;
        case InputIntent::InRedirect:
        case InputIntent::ArgUnquoted:
            if (!p.inPath) return false;
            if (wantsStream) { if (!makeFileIn(*p.inPath)) return false; }
            else if (wantsString) { if (!slurpFile(*p.inPath, p.norm.rawString)) return false; }
            // NoArg: ignore
            break;
        case InputIntent::ArgQuoted:
            if (wantsStream) { if (!makeStringIn(p.norm.rawString)) return false; }
            // wantsString uses p.norm.rawString directly
            break;
        case InputIntent::Console:
            if (wantsStream) { if (!makeConsoleIn()) return false; }
            else if (wantsString) { if (!slurpConsole(p.norm.rawString)) return false; }
            // NoArg: ignore
            break;
    }

    // -------- OUTPUT --------
    switch (p.outIntent) {
        case OutputIntent::PipeOut:
            if (!makePipeOut()) return false;
            break;
        case OutputIntent::Append:
            if (!p.outPath || !makeFileOut(*p.outPath, /*append=*/true)) return false;
            break;
        case OutputIntent::Overwrite:
            if (!p.outPath || !makeFileOut(*p.outPath, /*append=*/false)) return false;
            break;
        case OutputIntent::Console:
            if (!makeConsoleOut()) return false;
            break;
    }

    // -------- POST --------
    if (!io.out) return false;
    if (wantsStream && !io.in) return false;
    return true;
}
