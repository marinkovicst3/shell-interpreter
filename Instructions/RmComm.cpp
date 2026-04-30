#include "RmComm.h"
#include <fstream>
#include "../Exceptions/SystemException.h"

using namespace std;

std::string RmCommand::getName() { return "rm"; }

bool RmCommand::accQArgs() { return false; }

bool RmCommand::hasOStream() { return false; }

bool RmCommand::canBeInPipe() { return false; }

void RmCommand::execute(istream &input, ostream &output) {
    ifstream fileIn(argument);
    if (!fileIn.is_open())
        throw SystemException("File '" + argument + "' does not exist");
    fileIn.close();
    remove(argument.c_str());
}
