#include "TouchComm.h"
#include <fstream>
#include "../Exceptions/SystemException.h"

using namespace std;

std::string TouchCommand::getName() { return "touch"; }

bool TouchCommand::accQArgs() { return false; }

bool TouchCommand::hasOStream() { return false; }

bool TouchCommand::canBeInPipe() { return false; }

void TouchCommand::execute(istream &input, ostream &output) {
    ifstream check(argument);
    if (check.is_open()) {
        check.close();
        throw SystemException("File '" + argument + "' already exists");
    }

    ofstream create(argument);
    if (!create) throw SystemException("Cant create '" + argument + "'");
}