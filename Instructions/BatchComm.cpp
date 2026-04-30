#include "BatchComm.h"
#include <fstream>
#include "../Core/Interpreter.h"
#include "../Exceptions/SystemException.h"

using namespace std;


string BatchCommand::getName() { return "batch"; }

bool BatchCommand::accQArgs() { return false; }

bool BatchCommand::canBeInPipe() { return false; }

void BatchCommand::execute(istream &input, ostream &output) {
    ifstream batchFile(argument);
    if (!batchFile.is_open()) {
        throw SystemException("File '" + argument + "' does not exist");
    }
    string line;
    Interpreter inter;
    while (getline(batchFile, line)) {
        if (line.empty()) continue;
        try {
            inter.executeLine(line, cin, output);
        }
        catch (const exception& e) {
            cerr << "Error in batch line [" << line << "]: " << e.what() << endl;
        }
    }
    batchFile.close();
}