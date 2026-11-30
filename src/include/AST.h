#pragma once
#include <cstdint>
#include <llvm/ADT/StringRef.h>
#include <llvm/Support/SMLoc.h>
#include <memory>
#include <vector>

class Expr {

public:
  enum Kind { EX_IntLiteral, EX_Binary };
  Expr(Kind k, llvm::SMLoc loc) : kind(k), loc(loc) {}
  virtual ~Expr() = default;

  Kind getKind() const { return kind; }
  llvm::SMLoc getLoc() const { return loc; }

private:
  Kind kind;
  llvm::SMLoc loc;
};

using ExprPtr = std::unique_ptr<Expr>;

class IntLiteral : public Expr {
  int64_t value;

public:
  IntLiteral(llvm::SMLoc loc, int64_t value)
      : Expr(EX_IntLiteral, loc), value(value) {}
  int64_t getValue() const { return value; }
  static bool classof(const Expr *e) { return e->getKind() == EX_IntLiteral; }
};

class BinaryExpr : public Expr {
public:
  enum Op { Add, Sub, Mul, Div };

private:
  Op operation;
  ExprPtr left, right;

public:
  BinaryExpr(llvm::SMLoc loc, Op op, ExprPtr l, ExprPtr r)
      : Expr(EX_Binary, loc), operation(op), left(std::move(l)),
        right(std::move(r)) {}

  Op getOperation() const { return operation; }
  Expr *getLeft() const { return left.get(); }
  Expr *getRight() const { return right.get(); }
  static bool classof(const Expr *e) { return e->getKind() == EX_Binary; }
};

class Stmt {
public:
  enum Kind {
    ST_Return,
    ST_Compound,
  };

  Stmt(Kind k, llvm::SMLoc loc) : kind(k), loc(loc) {}
  virtual ~Stmt();

  Kind getKind() const { return kind; }
  llvm::SMLoc getLoc() const { return loc; }

private:
  Kind kind;
  llvm::SMLoc loc;
};

class ReturnStmt : public Stmt {
  ReturnStmt(llvm::SMLoc loc, ExprPtr expr)
      : Stmt(ST_Return, loc), toReturn(std::move(expr)) {}
  Expr *getToReturn() { return toReturn.get(); }
  static bool classof(const Stmt *s) { return s->getKind() == ST_Return; }

private:
  ExprPtr toReturn;
};

class CompoundStmt : public Stmt {
public:
  CompoundStmt(llvm::SMLoc loc, ExprPtr expr) : Stmt(ST_Return, loc), body() {}
  static bool classof(const Stmt *s) { return s->getKind() == ST_Return; }
  const std::vector<std::unique_ptr<Stmt>> &getBody() const { return body; }
  void addStmt(std::unique_ptr<Stmt> s) { body.push_back(std::move(s)); }

private:
  std::vector<std::unique_ptr<Stmt>> body;
};
