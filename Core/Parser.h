#ifndef OOP_PARSER_H
#define OOP_PARSER_H
#include "Token.h"
#include "../Instructions/Command.h"
#include <vector>
#include <memory>

struct ParsedCommand {
    std::unique_ptr<Command> cmd;
    std::string option;
    std::string argument;
    std::string inFile;
    std::string outFile;
    std::string search;
    std::string replace;
    bool isQuotedArg = false;
    bool isAppend = false;
    bool hasPipeOut = false;
    bool hasPipeIn = false;
};

class Parser {
public:
    std::vector<ParsedCommand> parse(std::vector<Token>& tokens);
private:
    ParsedCommand processSegment(std::vector<Token>& tokens, bool hasPipeIn,bool hasPipeOut);
    void checkAndSet(ParsedCommand& cmd);
    std::vector<std::vector<Token>> splitByPipes(std::vector<Token>& tokens);
    std::unique_ptr<Command> createCommand(std::string& name);
};

#endif //OOP_PARSER_H