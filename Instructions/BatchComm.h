#ifndef OOP_BATCHCOMM_H
#define OOP_BATCHCOMM_H
#include "Command.h"

class BatchCommand : public Command {
public:
    std::string getName() override;
    bool accQArgs() override;
    bool canBeInPipe() override;
    void execute(std::istream &input, std::ostream &output) override;
};

#endif //OOP_BATCHCOMM_H