#ifndef OOP_SYNTAXEXCEPTION_H
#define OOP_SYNTAXEXCEPTION_H
#include "ProgramException.h"

class SyntaxException : public ProgramException {
public:
    SyntaxException(std::string msg): ProgramException("Syntax Error: "+msg+'\n'){}
};

#endif //OOP_SYNTAXEXCEPTION_H