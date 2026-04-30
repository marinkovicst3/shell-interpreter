#include "../Core/Parser.h"
#include "../Exceptions/SyntaxException.h"
#include "../Exceptions/SemanticException.h"
#include "../Instructions/EchoComm.h"
#include "../Instructions/TimeComm.h"
#include "../Instructions/DateComm.h"
#include "../Instructions/WcComm.h"
#include "../Instructions/PromptComm.h"
#include "../Instructions/TouchComm.h"
#include "../Instructions/TruncateComm.h"
#include "../Instructions/RmComm.h"
#include "../Instructions/HeadComm.h"
#include "../Instructions/TrComm.h"
#include "../Instructions/BatchComm.h"

using namespace std;

std::unique_ptr<Command> Parser::createCommand(string &name) {
    if (name == "echo") return make_unique<EchoCommand>();
    if (name == "wc") return make_unique<WcCommand>();
    if (name == "time") return make_unique<TimeCommand>();
    if (name == "date") return make_unique<DateCommand>();
    if (name == "touch") return make_unique<TouchCommand>();
    if (name == "prompt") return make_unique<PromptCommand>();
    if (name == "truncate") return make_unique<TruncateCommand>();
    if (name == "rm") return make_unique<RmCommand>();
    if (name == "tr") return make_unique<TrCommand>();
    if (name == "head") return make_unique<HeadCommand>();
    if (name == "batch") return make_unique<BatchCommand>();
    throw SemanticException("Unknown command '" + name+"'");
}

vector<ParsedCommand> Parser::parse(vector<Token>& tokens) {
    vector<vector<Token>> segments = splitByPipes(tokens);
    vector<ParsedCommand> pipeline;

    for (int i = 0; i < segments.size(); i++) {
        bool hasPipeIn = (i > 0);
        bool hasPipeOut = (i < segments.size() - 1);

        ParsedCommand pc = processSegment(segments[i], hasPipeIn, hasPipeOut);
        checkAndSet(pc);
        pipeline.push_back(std::move(pc));
    }

    return pipeline;
}

void Parser::checkAndSet(ParsedCommand &pc) {
    if (!pc.outFile.empty() && !pc.cmd->hasOStream())
        throw SyntaxException("Command '"+pc.cmd->getName()+"' does not have output stream");
    if (!pc.cmd->accFArgs() && pc.cmd->accQArgs() && pc.argument.empty() && !pc.hasPipeIn)
        throw SyntaxException("Command '"+pc.cmd->getName()+"' must have quoted argument");
    if (!pc.cmd->accQArgs() && pc.cmd->accFArgs() && pc.argument.empty() && pc.inFile.empty() && !pc.hasPipeIn)
        throw SyntaxException("Command '"+pc.cmd->getName()+"' must have file argument");
    if (pc.cmd->accOptions() && pc.option.empty())
        throw SyntaxException("Command '"+pc.cmd->getName()+"' must have option");
    if (pc.cmd->getName() == "tr" && pc.search.empty())
        throw SyntaxException("Command '"+pc.cmd->getName()+"' must have search argument");
    if (pc.cmd->accOptions()) pc.cmd->setOption(pc.option);
    if (pc.cmd->getName() == "tr") {
        if (!pc.search.empty()) pc.cmd->setSearch(pc.search);
        pc.cmd->setReplace(pc.replace);
    }
    if (pc.hasPipeIn) return;
    if (!pc.argument.empty()) pc.cmd->setArgument(pc.argument);
}

ParsedCommand Parser::processSegment(vector<Token> &tokens, bool hasPipeIn, bool hasPipeOut) {
    if (tokens[0].getType() != TokenType::COMMAND)
        throw SyntaxException("Command segment must start with a command");
    ParsedCommand pc;
    pc.hasPipeOut = hasPipeOut;
    pc.hasPipeIn = hasPipeIn;
    string cmdName = tokens[0].getData();
    pc.cmd = createCommand(cmdName);
    if (!pc.cmd->canBeInPipe() && (hasPipeIn || hasPipeOut))
        throw SyntaxException("Command '"+pc.cmd->getName() +"' cannot be in a pipeline");
    if (!pc.cmd->hasIStream() &&  hasPipeIn )
        throw SyntaxException("Command '"+pc.cmd->getName() +"' can be only at the start of the pipeline");
    if (!pc.cmd->hasOStream() && hasPipeOut)
        throw SyntaxException("Command '"+pc.cmd->getName() +"' can be only at the end of the pipeline");

    bool replaceFound = false;
    bool searchFound = false;
    bool optFound = false;
    bool argFound = false;
    bool redirIn = false;
    bool redirOut = false;
    bool awaitInFile = false;
    bool awaitOutFile = false;

    for (int i = 1; i < tokens.size(); i++) {
        Token& t = tokens[i];
        if (t.getType() == TokenType::WORD)
            throw SyntaxException("Unknown word '" + t.getData() + "'");
        if (awaitOutFile) {
            if (t.getType() != TokenType::FILE_ARG)
                throw SyntaxException("Expected filename after '>','>>'");
            pc.outFile = t.getData();
            awaitOutFile = false;
            continue;
        }
        if (awaitInFile) {
            if (t.getType() != TokenType::FILE_ARG)
                throw SyntaxException("Expected filename after '<'");
            pc.inFile = t.getData();
            awaitInFile = false;
            continue;
        }
        if (t.getType() == TokenType::QUOTED_OPTION) {
            if (pc.cmd->getName() != "tr") throw SyntaxException("Invalid search option");
            if (searchFound) throw SyntaxException("Only one search option allowed");
            searchFound = true;
            pc.search = t.getData();
        }
        else if (t.getType() == TokenType::OPTION) {
            if (!pc.cmd->accOptions()) throw SyntaxException("Command '"+pc.cmd->getName()+"' does not accept options");
            if (argFound) throw SyntaxException("Option cannot appear after argument");
            if (optFound) throw SyntaxException("Only one option allowed");
            pc.option = t.getData();
            optFound = true;
        }
        else if (t.getType() == TokenType::FILE_ARG) {
            if (hasPipeIn) throw SyntaxException("Cannot have both pipe and own input");
            if (!pc.cmd->accFArgs()) throw SyntaxException("Command '"+pc.cmd->getName()+"' does not accept file arguments");
            if (redirIn) throw SyntaxException("Cannot have both file argument and redirection input");
            if (argFound) throw SyntaxException("Command '"+pc.cmd->getName()+ "' accepts only one argument");
            if (pc.cmd->getName() == "tr" && (searchFound || replaceFound))
                throw SyntaxException("Command 'tr' should be: tr [argument] -what [with]");
            pc.argument = t.getData();
            argFound = true;
        }
        else if (t.getType() == TokenType::QUOTED_ARG) {
            if (!pc.cmd->accQArgs()) throw SyntaxException("Command '"+pc.cmd->getName()+"' does not accept quoted arguments");
            if (pc.cmd->getName() == "tr") {
                if (replaceFound) throw SyntaxException("Command tr does not accept two replace arguments");
                if (!searchFound) throw SyntaxException("Command tr must accept search argument before replace");
                replaceFound = true;
                pc.replace = t.getData();
                continue;
            }
            if (hasPipeIn) throw SyntaxException("Cannot have both pipe and own input");
            if (redirIn) throw SyntaxException("Cannot have both quoted argument and redirection input");
            if (argFound) throw SyntaxException("Command '"+pc.cmd->getName()+ "' accepts only one argument");
            pc.argument = t.getData();
            pc.isQuotedArg = true;
            argFound = true;
        }
        else if (t.getType() == TokenType::REDIR_IN) {
            if (argFound) throw SyntaxException("Cannot have both redirection input and argument");
            if (redirIn) throw SyntaxException("Cannot have multiple input redirections");
            if (hasPipeIn) throw SyntaxException("Cannot have both pipe and redirection input");
            awaitInFile = true;
            redirIn = true;
        }
        else if (t.getType() == TokenType::REDIR_OUT || t.getType() == TokenType::REDIR_APPEND) {
            if (redirOut) throw SyntaxException("Cannot have multiple output redirections");
            if (hasPipeOut) throw SyntaxException("Cannot have both pipe and redirection output");
            pc.isAppend = (t.getType() == TokenType::REDIR_APPEND);
            redirOut = true;
            awaitOutFile = true;
        }
    }

    return pc;
}

vector<vector<Token>> Parser::splitByPipes(vector<Token>& tokens) {

    if (tokens[0].getType() == TokenType::PIPE)
        throw SyntaxException("Command line cannot start with a pipe");

    vector<vector<Token>> slices;
    vector<Token> currentSlice;

    for (int i = 0; i < tokens.size(); i++) {
        if (tokens[i].getType() == TokenType::PIPE) {
            if (i + 1 >= tokens.size() || tokens[i+1].getType() == TokenType::END)
                throw SyntaxException("Pipe cannot be last");
            if (tokens[i+1].getType() == TokenType::PIPE)
                throw SyntaxException("Multiple consecutive pipes");
            currentSlice.push_back(Token("",TokenType::END));
            slices.push_back(currentSlice);
            currentSlice.clear();
        }
        else if (tokens[i].getType() != TokenType::END) {
            currentSlice.push_back(tokens[i]);
        }
    }
    if (!currentSlice.empty()) {
        currentSlice.push_back(Token("",TokenType::END));
        slices.push_back(currentSlice);
    }
    return slices;
}