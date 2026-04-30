#include "../Core/Interpreter.h"
#include "../Exceptions/SystemException.h"
#include <memory>
#include <sstream>
#include <fstream>
using namespace std;

void Interpreter::runPipeline(vector<ParsedCommand>& pipeline,istream& defIn, ostream& defOut) {
    shared_ptr<stringstream> pipeBuffer = nullptr;

    for (int i = 0; i < pipeline.size(); i++) {
        ParsedCommand& pc = pipeline[i];

        istream* inputPtr = &defIn;
        ifstream fileIn;
        shared_ptr<stringstream> quotedArgHelper = nullptr;

        if (!pc.inFile.empty()) {
            fileIn.open(pc.inFile);
            if (!fileIn) throw SystemException("File '" + pc.argument+ "' does not exist");
            inputPtr = &fileIn;
        }
        else if (pc.isQuotedArg && !pc.argument.empty()) {
            quotedArgHelper = make_shared<stringstream>(pc.argument);
            inputPtr = quotedArgHelper.get();
        }
        else if (!pc.argument.empty() && pc.cmd->getName()!="touch" && pc.cmd->getName() != "rm") {
            fileIn.open(pc.argument);
            if (!fileIn) throw SystemException("File '" + pc.argument+ "' does not exist");
            inputPtr = &fileIn;
        }
        else if (i > 0 && pipeBuffer != nullptr) {
            inputPtr = pipeBuffer.get();
        }

        ostream* outputPtr = &defOut;
        ofstream fileOut;
        shared_ptr<stringstream> nextPipeBuffer = nullptr;

        if (!pc.outFile.empty()) {
            auto mode = pc.isAppend ? ios::app : ios::out;
            fileOut.open(pc.outFile, mode);
            if (!fileOut) throw SystemException("Cannot open output file: " + pc.outFile);
            outputPtr = &fileOut;
        }
        else if (pc.hasPipeOut) {
            nextPipeBuffer = make_shared<stringstream>();
            outputPtr = nextPipeBuffer.get();
        }
        pc.cmd->execute(*inputPtr, *outputPtr);
        pipeBuffer = nextPipeBuffer;
    }
}

void Interpreter::executeLine(string &line, istream &defIn, ostream &defOut) {
    if (line.empty()) return;
    try {
        std::vector<Token> tokens = lexer.tokenize(line);
        std::vector<ParsedCommand> pipeline = parser.parse(tokens);
        runPipeline(pipeline, defIn, defOut);
    }
    catch (const ProgramException& e) {
        cout << e.what();
    }
}
