#include "TimeComm.h"

using namespace std;

string TimeCommand::getName() { return "time"; }

bool TimeCommand::hasIStream() { return false; }

bool TimeCommand::accFArgs() { return false; }

bool TimeCommand::accQArgs() { return false; }

void TimeCommand::execute(istream &input,ostream &output) {
    time_t t = time(nullptr);
    tm* now = localtime(&t);
    output<<now->tm_hour<<":"<<now->tm_min<<":"<<now->tm_sec<<endl;
}
