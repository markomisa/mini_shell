#include "stream/FileStream.h"
#include <sstream>
#include <ios>

bool FileIn::open(const std::string& path) {
    close();
    in_.open(path, std::ios::in | std::ios::binary);
    return static_cast<bool>(in_);
}

bool FileIn::good() const {
    return static_cast<bool>(in_);
}

bool FileIn::readAll(std::string& out) {
    if (!in_) return false;
    std::ostringstream ss;
    ss << in_.rdbuf();
    if (!in_.good() && !in_.eof()) return false;
    out += ss.str();
    return true;
}

void FileIn::close() {
    if (in_.is_open()) in_.close();
}

bool FileOut::openTrunc(const std::string& path) {
    close();
    out_.open(path, std::ios::out | std::ios::binary | std::ios::trunc);
    return static_cast<bool>(out_);
}

bool FileOut::openAppend(const std::string& path) {
    close();
    out_.open(path, std::ios::out | std::ios::binary | std::ios::app);
    return static_cast<bool>(out_);
}

bool FileOut::good() const {
    return static_cast<bool>(out_);
}

bool FileOut::writeAll(const std::string& s) {
    if (!out_) return false;
    out_.write(s.data(), static_cast<std::streamsize>(s.size()));
    return static_cast<bool>(out_);
}

void FileOut::flush() {
    if (out_) out_.flush();
}

void FileOut::close() {
    if (out_.is_open()) out_.close();
}
