#ifndef STREAM_H
#define STREAM_H

#include <iostream>

class InStream {
public:
    virtual ~InStream() = default;
    virtual bool good() const = 0;
    virtual bool readAll(std::string& out) = 0; // append; returns success
    virtual void close() = 0;
};

class OutStream {
public:
    virtual ~OutStream() = default;
    virtual bool good() const = 0;
    virtual bool writeAll(const std::string& s) = 0; // returns success
    virtual void flush() = 0;
    virtual void close() = 0;
};

#endif // STREAM_H
