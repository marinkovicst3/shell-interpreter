#include "TrComm.h"
#include "../Exceptions/SemanticException.h"
#include "../Exceptions/SystemException.h"
#include <vector>

using namespace std;

std::string TrCommand::getName() { return "tr"; }

void TrCommand::setSearch(string &srch) {
    if (srch.length() < 4)
        throw SemanticException("Invalid search pattern");
    string s = srch.substr(2);
    if (s.back() == '"') {
        s = s.substr(0, s.length()-1);
    }
    search = s;
}

void TrCommand::setReplace(string &rep) {
    if (!rep.empty()) replace = rep;
    else replace = "";
}

void TrCommand::execute(istream &input, ostream &output) {
    char c;
    string buffer = "";
    int sLen = search.length();
    vector<string> finalContent;


    while (input.get(c)) {
        buffer += c;

        if (buffer.length() >= sLen) {
            if (buffer.substr(buffer.length() - sLen) == search) {
                string pre = buffer.substr(0, buffer.length() - sLen);
                if (!pre.empty()) {
                    finalContent.push_back(pre);
                }
                finalContent.push_back(replace);
                buffer = "";
            }
        }
    }
    input.clear();

    if (!buffer.empty()) {
        finalContent.push_back(buffer);
    }

    for (int i = 0; i < finalContent.size(); i++) {
        output << finalContent[i];
    }
}
