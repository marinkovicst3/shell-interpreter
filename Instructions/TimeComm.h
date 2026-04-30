#ifndef OOP_TIMECOMM_H
#define OOP_TIMECOMM_H

#include "Command.h"

class TimeCommand: public Command {
public:
    std::string getName() override;
    bool hasIStream() override;
    bool accQArgs() override;
    bool accFArgs() override;
    void execute(std::istream& input, std::ostream& output) override;
};

#endif //OOP_TIMECOMM_H