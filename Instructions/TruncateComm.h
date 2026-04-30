#ifndef OOP_TRUNCATECOMM_H
#define OOP_TRUNCATECOMM_H
#include "Command.h"

class TruncateCommand :public Command{
public:
    std::string getName() override;
    bool accQArgs() override;
    bool hasOStream() override;
    bool canBeInPipe() override;
    void execute(std::istream &input, std::ostream &output) override;
};

#endif //OOP_TRUNCATECOMM_H