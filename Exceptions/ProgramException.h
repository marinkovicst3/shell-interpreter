#ifndef OOP_PROGRAMEXCEPTION_H
#define OOP_PROGRAMEXCEPTION_H

#include <exception>
#include <string>

class ProgramException : public std::exception {
public:
    ProgramException(std::string msg) : msg(msg) {}
    const char * what() const noexcept override { return msg.c_str(); }
protected:
    std::string msg;
};

#endif //OOP_PROGRAMEXCEPTION_H