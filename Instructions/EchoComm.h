#ifndef OOP_ECHOCOMM_H
#define OOP_ECHOCOMM_H
#include "Command.h"

class EchoCommand : public Command {
public:
    std::string getName() override;
    void execute(std::istream& input, std::ostream& output) override;
};
#endif //OOP_ECHOCOMM_H