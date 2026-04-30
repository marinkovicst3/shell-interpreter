#ifndef OOP_INTERPRETER_H
#define OOP_INTERPRETER_H

#include <vector>
#include <string>
#include "../Core/Lexer.h"
#include "Parser.h"

class Interpreter {
public:
    Interpreter() = default;
    void executeLine(std::string& line, std::istream& defIn, std::ostream& defOut);
    void runPipeline(std::vector<ParsedCommand>& pipeline, std::istream& defIn, std::ostream& defOut);

private:
    Lexer lexer;
    Parser parser;
};

#endif //OOP_INTERPRETER_H