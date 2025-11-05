#ifndef INTERPRETER_H
#define INTERPRETER_H

#include <string>

#include "core/Lexer.h"
#include "core/Parser.h"
#include "core/Orchestrator.h"
#include "core/Reader.h"
class Orchestrator;

class Interpreter {
public:
    static Interpreter* Instance();
    
    void printPrompt();

    void setPrompt(const std::string c);

    void run();
    
    ~Interpreter();

private:
    Interpreter();
    std::string prompt_ = "$ ";
    Lexer *lexer_;
    Parser *parser_;
    Orchestrator *orch_;
    Reader *rdr_;
};

#endif // INTERPRETER_H
