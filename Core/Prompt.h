#ifndef OOP_PROMPT_H
#define OOP_PROMPT_H

#include <string>

class Prompt {
public:
    static Prompt* getInstance();
    std::string getPrompt();
    void setPrompt(std::string& pr);
private:
    std::string prompt;
    static Prompt* instance;
    Prompt();
};

#endif //OOP_PROMPT_H