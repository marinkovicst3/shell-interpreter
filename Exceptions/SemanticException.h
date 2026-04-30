#ifndef OOP_SEMANTICEXCEPTION_H
#define OOP_SEMANTICEXCEPTION_H
#include "ProgramException.h"

class SemanticException : public ProgramException{
public:
    SemanticException(std::string msg):ProgramException("Semantic Error: "+msg+'\n'){}
};

#endif //OOP_SEMANTICEXCEPTION_H