#ifndef LOX_EXPR_H
#define LOX_EXPR_H

#include <any>
#include <memory>
#include "lox/token.h"

class Expr {
 public:
  class Binary;
  class Grouping;
  class Literal;
  class Unary;

  class Visitor {
   public:
    virtual std::any visitBinaryExpr(const Binary& expr) = 0;
    virtual std::any visitGroupingExpr(const Grouping& expr) = 0;
    virtual std::any visitLiteralExpr(const Literal& expr) = 0;
    virtual std::any visitUnaryExpr(const Unary& expr) = 0;
    virtual ~Visitor() = default;
  };

  virtual ~Expr() = default;
  virtual std::any accept(Visitor& visitor) const = 0;
};

class Expr::Binary : public Expr {
 public:
  Binary(std::unique_ptr<Expr> left, Token op, std::unique_ptr<Expr> right)
      : left(std::move(left)),
        op(std::move(op)),
        right(std::move(right)) {}

  std::any accept(Visitor& visitor) const override {
    return visitor.visitBinaryExpr(*this);
  }

  std::unique_ptr<Expr> left;
  Token op;
  std::unique_ptr<Expr> right;
};

class Expr::Grouping : public Expr {
 public:
  Grouping(std::unique_ptr<Expr> expression)
      : expression(std::move(expression)) {}

  std::any accept(Visitor& visitor) const override {
    return visitor.visitGroupingExpr(*this);
  }

  std::unique_ptr<Expr> expression;
};

class Expr::Literal : public Expr {
 public:
  Literal(std::any value) : value(std::move(value)) {}

  std::any accept(Visitor& visitor) const override {
    return visitor.visitLiteralExpr(*this);
  }

  std::any value;
};

class Expr::Unary : public Expr {
 public:
  Unary(Token op, std::unique_ptr<Expr> right)
      : op(std::move(op)),
        right(std::move(right)) {}

  std::any accept(Visitor& visitor) const override {
    return visitor.visitUnaryExpr(*this);
  }

  Token op;
  std::unique_ptr<Expr> right;
};

#endif // LOX_EXPR_H
