#include "lox/scanner.h"
#include "lox/lox.h"

Scanner::Scanner(std::string source) : source(std::move(source)) {}

const std::unordered_map<std::string, TokenType> Scanner::keywords = {
    {"and", TokenType::AND},
    {"class", TokenType::CLASS},
    {"else", TokenType::ELSE},
    {"false", TokenType::FALSE},
    {"for", TokenType::FOR},
    {"fun", TokenType::FUN},
    {"if", TokenType::IF},
    {"nil", TokenType::NIL},
    {"or", TokenType::OR},
    {"print", TokenType::PRINT},
    {"return", TokenType::RETURN},
    {"super", TokenType::SUPER},
    {"this", TokenType::THIS},
    {"true", TokenType::TRUE},
    {"var", TokenType::VAR},
    {"while", TokenType::WHILE}
};

bool Scanner::isAtEnd() { return current >= source.length(); }

char Scanner::advance() {
  return source[current++];
}

void Scanner::addToken(TokenType type) {
  addToken(type, std::any{});
}

void Scanner::addToken(TokenType type, std::any literal) {
  std::string text = source.substr(start, current - start);
  tokens.emplace_back(type, std::move(text), std::move(literal), line);
}

bool Scanner::isAlpha(char c) {
  return (c >= 'A' && c <= 'Z') ||
         (c >= 'a' && c <= 'z') ||
         c == '_';
}

bool Scanner::isAlphaNumeric(char c) {
  return isAlpha(c) || isDigit(c);
}

bool Scanner::isDigit (char c) {
  return c >= '0' && c <= '9';
}

void Scanner::identifier () {
  while (isAlphaNumeric(peek())) advance();

  std::string text = source.substr(start, current - start);
  TokenType type = TokenType::IDENTIFIER;

  auto it = keywords.find(text);
  if (it != keywords.end())
    type = it->second;

  addToken(type);
}

void Scanner::number() {
  while (isDigit(peek())) advance();

  if (peek() == '.' && isDigit(peekNext())) {
    advance();

    while (isDigit(peek())) advance();
  }
  
  double value = std::stod(source.substr(start, current - start));
  addToken(TokenType::NUMBER, value);
}

void Scanner::string() {
  while (peek() != '"' && !isAtEnd()) {
    if (peek() == '\n') line++;
    advance();
  }
  
  if(isAtEnd()) {
    error(line, "Unterminated string.");
    return;
  }

  advance();

  std::string value = source.substr(start + 1, current -1 - start - 1);
  addToken(TokenType::STRING, value);
}

bool Scanner::match(char expected) {
  if (isAtEnd()) return false;
  if (source[current] != expected) return false;

  current++;
  return true;
}

char Scanner::peek() {
  if (isAtEnd()) return '\0';
  return source[current];
}

char Scanner::peekNext() {
  if (current + 1 >= source.length()) return '\0';
  return source[current + 1];
}

std::vector<Token> Scanner::scanTokens() {
  while (!isAtEnd()) {
    start = current;
    scanToken();
  }

  tokens.emplace_back(TokenType::eof, "", std::any{}, line);
  return tokens;
}

void Scanner::scanToken() {
  char c = advance();
  switch (c) {
  case '(':
    addToken(TokenType::LEFT_PAREN);
    break;
  case ')':
    addToken(TokenType::RIGHT_PAREN);
    break;
  case '{':
    addToken(TokenType::LEFT_BRACE);
    break;
  case '}':
    addToken(TokenType::RIGHT_BRACE);
    break;
  case ',':
    addToken(TokenType::COMMA);
    break;
  case '.':
    addToken(TokenType::DOT);
    break;
  case '-':
    addToken(TokenType::MINUS);
    break;
  case '+':
    addToken(TokenType::PLUS);
    break;
  case ';':
    addToken(TokenType::SEMICOLON);
    break;
  case '*':
    addToken(TokenType::STAR);
    break;
  case  '!':
    addToken(match('=') ? TokenType::BANG_EQUAL : TokenType::EQUAL);
      break;
  case '=' :
    addToken(match('=') ? TokenType::EQUAL_EQUAL : TokenType::EQUAL);
    break;
  case  '<':
    addToken(match('=') ? TokenType::LESS_EQUAL : TokenType::LESS);
      break;
  case '>' :
    addToken(match('=') ? TokenType::GREATER_EQUAL : TokenType::GREATER);
    break;
  case '/' :
    if (match('/')) {
      while (peek() != '\n' && !isAtEnd()) advance();
    } else {
      addToken(TokenType::SLASH);
    }
    break;
  case ' ' :
  case '\r' :
  case '\t' : 
    break;
  case '\n' :
    line++;
    break;
  case '"' :
    string();
    break;
  default:
    if (isDigit(c))  number();
    else if (isAlpha(c)) identifier();
    else
    error(line, "Unexpected charecter.");
    break;
  }
}
