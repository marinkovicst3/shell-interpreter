#ifndef OOP_WC_H
#define OOP_WC_H
#include "Command.h"

class WcCommand : public Command{
public:
    std::string getName() override;
    void setOption(std::string &opt) override;
    bool accOptions() override;
    void execute(std::istream &input, std::ostream &output) override;
};
#endif //OOP_WC_H