#ifndef LOX_PARSER_H
#define LOX_PARSER_H

#include <any>
#include <initializer_list>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
#include "lox/expr.h"
#include "lox/token.h"

class Parser {
 public:
  explicit Parser(std::vector<Token> tokens)
      : tokens_(std::move(tokens)) {}

  std::unique_ptr<Expr> parse() {
    try {
      return expression();
    } catch (const ParseError&) {
      return nullptr;
    }
  }

 private:
  struct ParseError : public std::runtime_error {
    ParseError() : std::runtime_error("") {}
  };

  std::vector<Token> tokens_;
  size_t current_ = 0;

  std::unique_ptr<Expr> expression() {
    return equality();
  }

  std::unique_ptr<Expr> equality() {
    auto expr = comparison();

    while (match({TokenType::BANG_EQUAL, TokenType::EQUAL_EQUAL})) {
      Token op = previous();
      auto right = comparison();
      expr = std::make_unique<Expr::Binary>(std::move(expr), op, std::move(right));
    }

    return expr;
  }

  std::unique_ptr<Expr> comparison() {
    auto expr = term();

    while (match({TokenType::GREATER, TokenType::GREATER_EQUAL,
                  TokenType::LESS, TokenType::LESS_EQUAL})) {
      Token op = previous();
      auto right = term();
      expr = std::make_unique<Expr::Binary>(std::move(expr), op, std::move(right));
    }

    return expr;
  }

  std::unique_ptr<Expr> term() {
    auto expr = factor();

    while (match({TokenType::MINUS, TokenType::PLUS})) {
      Token op = previous();
      auto right = factor();
      expr = std::make_unique<Expr::Binary>(std::move(expr), op, std::move(right));
    }

    return expr;
  }

  std::unique_ptr<Expr> factor() {
    auto expr = unary();

    while (match({TokenType::SLASH, TokenType::STAR})) {
      Token op = previous();
      auto right = unary();
      expr = std::make_unique<Expr::Binary>(std::move(expr), op, std::move(right));
    }

    return expr;
  }

  std::unique_ptr<Expr> unary() {
    if (match({TokenType::BANG, TokenType::MINUS})) {
      Token op = previous();
      auto right = unary();
      return std::make_unique<Expr::Unary>(op, std::move(right));
    }

    return primary();
  }

  std::unique_ptr<Expr> primary() {
    if (match({TokenType::FALSE})) return std::make_unique<Expr::Literal>(false);
    if (match({TokenType::TRUE})) return std::make_unique<Expr::Literal>(true);
    if (match({TokenType::NIL})) return std::make_unique<Expr::Literal>(std::any{});

    if (match({TokenType::NUMBER, TokenType::STRING})) {
      return std::make_unique<Expr::Literal>(previous().literal);
    }

    if (match({TokenType::LEFT_PAREN})) {
      auto expr = expression();
      consume(TokenType::RIGHT_PAREN, "Expect ')' after expression.");
      return std::make_unique<Expr::Grouping>(std::move(expr));
    }

    throw error(peek(), "Expect expression.");
  }

  bool match(const std::vector<TokenType>& types) {
    for (TokenType type : types) {
      if (check(type)) {
        advance();
        return true;
      }
    }
    return false;
  }

  Token consume(TokenType type, const std::string& message) {
    if (check(type)) return advance();
    throw error(peek(), message);
  }

  bool check(TokenType type) const {
    if (isAtEnd()) return false;
    return peek().type == type;
  }

  Token advance() {
    if (!isAtEnd()) current_++;
    return previous();
  }

  bool isAtEnd() const {
    return peek().type == TokenType::END_OF_FILE;
  }

  const Token& peek() const {
    return tokens_[current_];
  }

  const Token& previous() const {
    return tokens_[current_ - 1];
  }

  ParseError error(const Token& token, const std::string& message) {
    std::cerr << "[line " << token.line << "] Error: " << message << "\n";
    return ParseError();
  }
};

#endif // LOX_PARSER_H
