#include "Reader.h"

using namespace std;

string Reader::readLine() {
    string line;
    if (!getline(*inStream,line)) inStream->clear();
    if (line.length()>512) line = line.substr(0,512);
    return line;
}

vector<string> Reader::readLines() {
    vector<string> lines;
    while (!inStream->eof()) {
        lines.push_back(readLine());
    }
    inStream->clear();
    return lines;
}
