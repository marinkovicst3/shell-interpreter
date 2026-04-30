#ifndef OOP_TRCOMM_H
#define OOP_TRCOMM_H
#include "Command.h"

class TrCommand : public Command {
public:
    std::string getName() override;
    void setSearch(std::string &rep) override;
    void setReplace(std::string &rep) override;
    void execute(std::istream &input, std::ostream &output) override;
};

#endif //OOP_TRCOMM_H