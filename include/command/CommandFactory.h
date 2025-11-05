#ifndef COMMANDFACTORY_H
#define COMMANDFACTORY_H

#include <string>
#include <vector>

class Command;

class CommandFactory {
public:
    std::unique_ptr<Command> create(const std::string& name) const; //create ne menja nista pa je const fja
};

#endif // COMMANDFACTORY_H
