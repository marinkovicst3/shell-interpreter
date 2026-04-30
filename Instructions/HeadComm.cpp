#include "HeadComm.h"
#include "../Exceptions/SyntaxException.h"
#include "../Exceptions/SemanticException.h"
#include <algorithm>
#include <vector>

using namespace std;

std::string HeadCommand::getName() { return "head"; }

bool HeadCommand::accOptions() { return true; }

void HeadCommand::setOption(std::string &opt) {
    if (opt.length() < 3) {
        throw SyntaxException("Invalid head option format. Expected -ncount");
    }
    string o = opt.substr(0, 2);
    string num = opt.substr(2);

    if (o != "-n") {
        throw SemanticException("Command head does not accept option '"+o+"'");
    }
    if (!all_of(num.begin(), num.end(), ::isdigit)) {
        throw SemanticException( num + " is not a number");
    }
    if (num.length() > 5) {
        throw SemanticException("Maximum 5 digits allowed for head");
    }
    option = opt;
}

void HeadCommand::execute(istream &input, ostream &output) {
    int num = stoi(option.substr(2));
    string line;
    vector<string> lines;
    while (getline(input, line)) {
        if (num>0) {
            lines.push_back(line);
        }
        num--;
    }
    input.clear();
    for (int i = 0; i < lines.size(); i++) {
        output<<lines[i]<<endl;
    }
}
