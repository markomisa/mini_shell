#ifndef BATCHCMD_H
#define BATCHCMD_H

#include "command/Command.h"

class Lexer;        // forward decls: only pointers stored
class Parser;
class Orchestrator;

class BatchCmd : public Command {
public:
    BatchCmd(Lexer* lex, Parser* parser, Orchestrator* orch)
        : lex_(lex), parser_(parser), orch_(orch) {}

    int execute(Data& d) override;   // uses Data& d (no redirection)

private:
    Lexer*        lex_;
    Parser*       parser_;
    Orchestrator* orch_;
};

#endif
