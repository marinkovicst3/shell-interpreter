#ifndef OOP_RMCOMM_H
#define OOP_RMCOMM_H
#include "Command.h"

class RmCommand:public Command {
public:
    std::string getName() override;
    bool accQArgs() override;
    bool hasOStream() override;
    bool canBeInPipe() override;
    void execute(std::istream &input, std::ostream &output) override;
};

#endif //OOP_RMCOMM_H