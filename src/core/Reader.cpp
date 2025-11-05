#include "core/Reader.h"
#include <iostream>
#include <limits>

#define MAX_LEN 512

std::string Reader::readLine() {
    
    std::string line;
    std::getline(std::cin, line);

    if (line.size() > MAX_LEN) {  //mora da se baci error neki ovde
        line.resize(MAX_LEN);
    }
    return line;
}
