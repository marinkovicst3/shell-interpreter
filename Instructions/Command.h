#ifndef OOP_COMMAND_H
#define OOP_COMMAND_H

#include <string>
#include <iostream>

class Command {
public:
    virtual ~Command() = default;

    virtual std::string getName() = 0;

    virtual void setOption(std::string& opt);
    virtual void setArgument(std::string& arg);
    virtual void setSearch(std::string& srch);
    virtual void setReplace(std::string& rep);

    virtual bool accOptions();
    virtual bool accQArgs();
    virtual bool accFArgs();
    virtual bool hasIStream();
    virtual bool hasOStream();
    virtual bool canBeInPipe();

    virtual void execute(std::istream& input, std::ostream& output) = 0;

protected:
    std::string option;
    std::string argument;
    std::string replace;
    std::string search;
};

inline void Command::setOption(std::string &opt) { option = opt; }
inline void Command::setArgument(std::string &arg) { argument = arg; }
inline void Command::setReplace(std::string &rep) { replace = rep; }
inline void Command::setSearch(std::string &srch) { search = srch; }

inline bool Command::hasIStream() { return true; }
inline bool Command::hasOStream() { return true; }
inline bool Command::accOptions() { return false; }
inline bool Command::accQArgs() { return true; }
inline bool Command::accFArgs() { return true; }
inline bool Command::canBeInPipe() { return true; }

#endif //OOP_COMMAND_H