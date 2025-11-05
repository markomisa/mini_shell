#ifndef FILESTREAM_H
#define FILESTREAM_H
#include "stream/Stream.h"
#include <fstream>
#include <string>

class FileIn : public InStream {
public:
    FileIn() = default;

    bool open(const std::string& path);
    bool good() const override;
    bool readAll(std::string& out) override; // append to 'out'
    void close() override;

private:
    std::ifstream in_;
};

class FileOut : public OutStream {
public:
    FileOut() = default;

    bool openTrunc(const std::string& path);
    bool openAppend(const std::string& path);
    bool good() const override;
    bool writeAll(const std::string& s) override;
    void flush() override;
    void close() override;

private:
    std::ofstream out_;
};


#endif 