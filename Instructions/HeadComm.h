#ifndef OOP_HEADCOMM_H
#define OOP_HEADCOMM_H
#include "Command.h"

class HeadCommand : public Command {
public:
    std::string getName() override;
    void setOption(std::string &opt) override;
    bool accOptions() override;
    void execute(std::istream &input, std::ostream &output) override;
};

#endif //OOP_HEADCOMM_H