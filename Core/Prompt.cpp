#include "../Core/Prompt.h"

Prompt* Prompt::instance = nullptr;

Prompt::Prompt():prompt("$"){}

Prompt* Prompt::getInstance() {
    if (instance ==nullptr) {
        instance = new Prompt();
    }
    return instance;
}

std::string Prompt::getPrompt() {
    return prompt;
}

void Prompt::setPrompt(std::string& pr) {
    prompt = pr;
}


