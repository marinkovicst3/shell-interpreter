#include "TruncateComm.h"
#include <fstream>

using namespace std;

std::string TruncateCommand::getName() { return "truncate"; }

bool TruncateCommand::accQArgs() { return false; }

bool TruncateCommand::canBeInPipe() { return false; }

bool TruncateCommand::hasOStream() { return false; }

void TruncateCommand::execute(istream &input, ostream &output) {
    ofstream trun(argument,ios::out | ios::trunc);
    if (trun.is_open()) trun.close();
}
