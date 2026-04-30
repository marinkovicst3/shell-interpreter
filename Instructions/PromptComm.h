#ifndef OOP_PROMPTCOMM_H
#define OOP_PROMPTCOMM_H
#include "Command.h"

class PromptCommand : public Command {
public:
    std::string getName() override;
    bool hasOStream() override;
    bool accFArgs() override;
    void execute(std::istream &input, std::ostream &output) override;
};

#endif //OOP_PROMPTCOMM_H