#ifndef OOP_TOUCHCOMM_H
#define OOP_TOUCHCOMM_H
#include "Command.h"

class TouchCommand : public Command {
public:
    std::string getName() override;
    bool hasOStream() override;
    bool canBeInPipe() override;
    bool accQArgs() override;
    void execute(std::istream &input, std::ostream &output) override;
};

#endif //OOP_TOUCHCOMM_H