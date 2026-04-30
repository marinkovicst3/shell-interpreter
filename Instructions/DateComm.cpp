#include "DateComm.h"

using namespace std;

std::string DateCommand::getName() { return "date"; }

bool DateCommand::hasIStream() { return false; }

bool DateCommand::accFArgs() { return false; }

bool DateCommand::accQArgs() { return false; }

void DateCommand::execute(istream &input, ostream &output) {
    time_t t = time(nullptr);
    tm* now = localtime(&t);
    output<<now->tm_mday<<"."<<now->tm_mon+1<<"."<<now->tm_year+1900<<endl;
}
