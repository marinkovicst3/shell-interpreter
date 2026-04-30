#include "../Core/Lexer.h"
#include "../Exceptions/LexicalException.h"
#include <algorithm>

using namespace std;

vector<Token> Lexer::tokenize(string &line) {
    vector<Token> tokens;
    vector<int> errors;
    int i = 0;
    bool first = true;

    while (i < line.size()) {
        skipWhiteSpaces(line, i);
        if (i >= line.size()) break;

        char c = line[i];

        if (c == '|') {
            tokens.push_back(Token("|", TokenType::PIPE));
            i++;
            first = true;
            continue;
        }
        if (c == '>') {
            if (i + 1 < line.size() && line[i + 1] == '>') {
                tokens.push_back(Token(">>", TokenType::REDIR_APPEND));
                i += 2;
            } else {
                tokens.push_back(Token(">", TokenType::REDIR_OUT));
                i++;
            }
            first = false;
            continue;
        }
        if (c == '<') {
            tokens.push_back(Token("<", TokenType::REDIR_IN));
            i++;
            first = false;
            continue;
        }

        if (c == '"') {
            string quoted = readQuoted(line, i, errors);
            tokens.push_back(Token(quoted, TokenType::QUOTED_ARG));
            first = false;
            continue;
        }

        int startPos = i;
        string word = readWord(line, i, errors);
        if (word.empty()) continue;

        TokenType type;
        if (first) {
            type = TokenType::COMMAND;
            first = false;
        }
        else if (word[0] == '-') {
            if (word.length() > 1 && word[1] == '"') {
                type = TokenType::QUOTED_OPTION;
            } else {
                type = TokenType::OPTION;
            }
        }
        else if (isFile(word)) {
            type = TokenType::FILE_ARG;
        }
        else {
            type = TokenType::WORD;
        }

        if (type != TokenType::FILE_ARG && type != TokenType::QUOTED_OPTION) {
            vector<int> potErr = findPotentionalErrors(line, startPos, i);
            errors.insert(errors.end(), potErr.begin(), potErr.end());
        }
        if (type == TokenType::QUOTED_OPTION && word.back() != '"') {
            int firstQuote = word.find('"');
            int lastQuote = word.find('"', firstQuote + 1);
            if (lastQuote!=string::npos && lastQuote < word.length()-1) {
                for (int j = i-1; j >= startPos + lastQuote + 1; j--) {
                    errors.push_back(j);
                }
            }
        }
        tokens.push_back(Token(word, type));
    }

    if (!errors.empty()) {
        sort(errors.begin(), errors.end());
        errors.erase(unique(errors.begin(), errors.end()), errors.end());
        throw LexicalException("unexpected characters:", errors, line);
    }
    tokens.push_back(Token("",TokenType::END));
    return tokens;
}

void Lexer::skipWhiteSpaces(string &line, int &i) {
    while (i < line.size() && isspace(line[i])) i++;
}

string Lexer::readQuoted(string& line, int& i, vector<int>& errors) {
    bool open = true;
    string word = "";
    int startIdx = i;
    i++;
    while (i < line.size()) {
        if (line[i] == '"') {
            open = false;
            i++;
            break;
        }
        word += line[i];
        i++;
    }
    if (open) errors.push_back(startIdx);
    return word;
}

string Lexer::readWord(string &line, int& i, vector<int>& errors) {
    string word;
    while (i < line.size() && !isspace(line[i]) &&
           line[i] != '|' && line[i] != '<' && line[i] != '>') {

        if (line[i] == '"') {
            string quoted = readQuoted(line, i, errors);
            word += '"' + quoted + '"';
        } else {
            word += line[i];
            i++;
        }
    }
    return word;
}

bool Lexer::isFile(string& str) {
    size_t dotPos = str.find_last_of('.');
    return (dotPos != string::npos && dotPos > 0 && dotPos < str.length() - 1);
}

vector<int> Lexer::findPotentionalErrors(string &line, int start, int end) {
    vector<int> found;
    for (int k = start; k < end; k++) {
        if (line[k] == '"') continue;

        if (!validChar(line[k])) {
            found.push_back(k);
        }
    }
    return found;
}

bool Lexer::validChar(char& c) {
    static const string invalidChars = "+%$^&*()={}[]:;?~`,./><|\"";
    return invalidChars.find(c) == string::npos;
}