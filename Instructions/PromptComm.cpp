#include "PromptComm.h"
#include "../Core/Prompt.h"

using namespace std;

std::string PromptCommand::getName() { return "prompt"; }

bool PromptCommand::hasOStream() { return false; }

bool PromptCommand::accFArgs() { return false; }

void PromptCommand::execute(std::istream &input, std::ostream &output) {
    string pom = "";
    char c;
    while (input.get(c))
        pom+=c;
    Prompt::getInstance()->setPrompt(pom);
}