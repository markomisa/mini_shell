#include "stream/StringStream.h"

bool StringStream::readAll(std::string& out) {
    out += buf_;
    buf_.clear();
    return true;
}

bool StringStream::writeAll(const std::string& s) {
    buf_ += s;
    return true;
}

std::string StringStream::take() {
    std::string tmp = std::move(buf_);
    buf_.clear();
    return tmp;
}

