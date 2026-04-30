#include "WcComm.h"
#include "../Exceptions/SemanticException.h"

using namespace std;

string WcCommand::getName() { return "wc"; }

void WcCommand::setOption(std::string &opt) {
    if (opt != "-w" && opt != "-c")
        throw SemanticException("Command wc does not accept option '"+opt+"'");
    option = opt;
}
bool WcCommand::accOptions() { return true; }

void WcCommand::execute(istream &input, ostream &output) {
    char c;
    int numW = 0,numC = 0;
    bool inWord = false;
    while (input.get(c)) {
        numC++;
        if (isspace(c)) {
            inWord = false;
        }
        else if (!inWord){
            inWord = true;
            numW++;
        }
    }
    input.clear();
    if (option == "-w") output<<numW;
    else if (option == "-c") output<<numC;
}
