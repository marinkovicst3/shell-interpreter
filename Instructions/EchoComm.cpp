#include "EchoComm.h"
#include <vector>

using namespace std;

std::string EchoCommand::getName() { return "echo"; }

void EchoCommand::execute(std::istream &input, std::ostream &output) {
    vector<string> lines;
    string line = "";
    char c;
    while (input.get(c)) {
        line+=c;
        if (c=='\n') {
            lines.push_back(line);
            line = "";
        }
    }
    input.clear();
    lines.push_back(line);
    for (int i = 0; i < lines.size(); i++) {
        output << lines[i];
    }
}
