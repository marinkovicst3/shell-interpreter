#ifndef OOP_LEXICALEXCEPTION_H
#define OOP_LEXICALEXCEPTION_H
#include "ProgramException.h"
#include <vector>

class LexicalException : public ProgramException {
public:
    LexicalException(std::string msg, std::vector<int> err, std::string com):
    ProgramException("Lexical Error: "+msg), errors(err), command(com) {
        fullReport = ProgramException::what();
        fullReport += "\n" + command + "\n";

        std::string pointers(command.length(), ' ');
        for (int i = 0;i<errors.size();i++) {
            pointers[errors[i]] = '^';
        }
        fullReport += pointers;
    }
    const char * what() const noexcept override { return fullReport.c_str(); }
private:
    std::vector<int> errors;
    std::string command;
    std::string fullReport;
};

#endif //OOP_LEXICALEXCEPTION_H