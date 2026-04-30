#ifndef OOP_LEXER_H
#define OOP_LEXER_H

#include "../Core/Token.h"
#include <vector>
#include <string>

class Lexer {
public:
    std::vector<Token> tokenize(std::string &line);
private:
    void skipWhiteSpaces(std::string &line, int &i);
    std::string readQuoted(std::string &line, int &i, std::vector<int> &errors);
    std::string readWord(std::string &line, int &i, std::vector<int> &errors);
    bool isFile(std::string &str);
    bool validChar(char &c);
    std::vector<int> findPotentionalErrors(std::string &line, int start, int end);
};

#endif // OOP_LEXER_H