#ifndef LOX_SCANNER_H
#define LOX_SCANNER_H

#include <string>
#include <vector>
#include <unordered_map>
#include <map>
#include "lox/token.h"

class Scanner {
  public:
    Scanner(std::string source);
    std::vector<Token> scanTokens();
  private:
    std::string source;
    std::vector<Token> tokens;
    static const std::unordered_map<std::string, TokenType> keywords;
    int line = 1;
    size_t start = 0;
    size_t current = 0;

    bool match(char expected);
    bool isAtEnd();
    bool isDigit(char c);
    bool isAlpha(char c);
    bool isAlphaNumeric(char c);
    void scanToken();
    void addToken(TokenType type);
    void addToken(TokenType type, std::any literal);
    char peek();
    char peekNext();
    char advance();

    void identifier();
    void number();
    void string();
};
#endif // !LOX_SCANNER_H
