#ifndef OOP_DATECOMM_H
#define OOP_DATECOMM_H

#include "Command.h"

class DateCommand: public Command {
public:
    std::string getName() override;
    bool hasIStream() override;
    bool accQArgs() override;
    bool accFArgs() override;
    void execute(std::istream& input, std::ostream& output) override;
};

#endif //OOP_DATECOMM_H