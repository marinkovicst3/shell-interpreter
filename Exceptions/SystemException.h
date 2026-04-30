#ifndef OOP_SYSTEMEXCEPTION_H
#define OOP_SYSTEMEXCEPTION_H
#include "ProgramException.h"

class SystemException : public ProgramException {
public:
    SystemException(std::string msg):ProgramException("System Exception: "+msg+'\n'){}
};

#endif //OOP_SYSTEMEXCEPTION_H