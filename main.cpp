#include "Core/Interpreter.h"
#include "Core/Prompt.h"
#include "Readers/ConsoleReader.h"
#include "Readers/Reader.h"

using namespace std;

int main() {
    unique_ptr<Reader> reader = make_unique<ConsoleReader>();
    Interpreter interpreter;

    while (true) {
        cout << endl;
        cout << Prompt::getInstance()->getPrompt() << " ";
        string line = reader->readLine();
        interpreter.executeLine(line, cin, cout);
    }
}