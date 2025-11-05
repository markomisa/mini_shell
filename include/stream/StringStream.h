#ifndef STRINGSTREAM_H
#define STRINGSTREAM_H
#include "stream/Stream.h"
#include <string>
#include <utility>

class StringStream : public InStream, public OutStream {
public:
    StringStream() = default;
    explicit StringStream(std::string initial) : buf_(std::move(initial)) {}

    // InStream
    bool good() const override { return true; }
    bool readAll(std::string& out) override; // appends then clears
    void close() override {}                  // no-op

    // OutStream
    bool writeAll(const std::string& s) override;
    void flush() override {}                  // no-op

    // Helper for zero-copy slurp
    const std::string& str() const { return buf_; }
    std::string take();                       // move out buffer, clear internal

private:
    std::string buf_;
};


#endif