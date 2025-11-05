#ifndef CONSOLESTREAM_H
#define CONSOLESTREAM_H

#include "stream/Stream.h"
#include <iostream>

class ConsoleIn : public InStream {
public:
    ConsoleIn() = default;

    bool good() const override;
    bool readAll(std::string& out) override; // append to 'out'
    void close() override {} // no-op
};

class ConsoleOut : public OutStream {
public:
    ConsoleOut() = default;

    bool good() const override;
    bool writeAll(const std::string& s) override;
    void flush() override;
    void close() override {} // no-op
};


#endif // CONSOLESTREAM_H
