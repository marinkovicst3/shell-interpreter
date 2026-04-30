#ifndef OOP_TOKEN_H
#define OOP_TOKEN_H
#include <string>

enum class TokenType {
    COMMAND,
    QUOTED_OPTION,
    WORD,
    FILE_ARG,
    QUOTED_ARG,
    OPTION,
    PIPE,
    REDIR_IN,
    REDIR_OUT,
    REDIR_APPEND,
    END
};

class Token {
public:
    Token(std::string val, TokenType type):data(val),type(type){}
    std::string& getData();
    TokenType getType();
private:
    std::string data;
    TokenType type;
};

inline std::string& Token::getData() {
    return data;
}

inline TokenType Token::getType() {
    return type;
}

#endif //OOP_TOKEN_H