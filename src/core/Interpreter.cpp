#include "core/Interpreter.h"

Interpreter* Interpreter::Instance() {
    static Interpreter inst;
    return &inst;
}

void Interpreter::printPrompt()
{
    std::cout << prompt_;
}

void Interpreter::setPrompt(const std::string c)
{
    prompt_ = c + ' ';
}



Interpreter::Interpreter():
    lexer_(new Lexer()),
    parser_(new Parser()),
    orch_(new Orchestrator()),
    rdr_(new Reader()) {}

Interpreter::~Interpreter() {
    delete orch_;
    delete parser_;
    delete lexer_;
    delete rdr_;
}

static void clear_screen_system() {
    #ifdef _WIN32
        std::system("cls");
    #else
        std::system("clear");
    #endif
}

void Interpreter::run() {
    clear_screen_system();
    while (true)
    {
        printPrompt();

        std::string line = rdr_->readLine();

        if(line == "exit" || line == "quit" || line == "q"){
            clear_screen_system();
            break;
        } 
        
        if(line == "clear"){
            clear_screen_system();
            continue;
        }

        auto tokens = lexer_->tokenize(line);
        if (tokens.empty()) continue;;

        const bool hasPipe = std::find(tokens.begin(), tokens.end(), "|") != tokens.end();
        if (hasPipe) {
            auto units = parser_->parsePipeline(tokens);
            orch_->runPipeline(units);
            continue;
        } else {
            auto unit = parser_->parseUnit(tokens);
            orch_->runCommandUnit(unit);
        }
    }       
}
