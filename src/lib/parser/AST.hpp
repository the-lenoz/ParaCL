#pragma once

#include <memory>
#include <ranges>
#include <span>
#include <string>
#include <string_view>
#include <vector>

#include "AST_interface.hpp"
#include "visitor.hpp"

/**
 * Basic class for AST node; Declares print function
 */
class ASTNode {
 public:
  virtual ~ASTNode() = default;
  virtual void Accept(paracl_parser::Visitor& visitor) const = 0;
};

/**
 * Base class for statement AST node.
 * could be if, while, print or assignment
 */
class StmtNode : public ASTNode {};

/**
 * Basic class for expression AST node; expressions are all the constructions
 * with values
 */
class ExprNode : public StmtNode {};

/**
 * Basic class for arithmetic expression AST node, could be addition,
 * substraction or term
 */
class ArithNode : public ExprNode {};

/**
 * Basic class for arithmetic term AST node - could be multiplication, division
 * or atom
 */
class TermNode : public ArithNode {};

/**
 * Basic class for atomic expression AST node - could be a numeric const,
 * variable, input sign or an expression in parentheses
 */
class AtomNode : public TermNode {};

/**
 * Question mark AST node - in ParaCL it means input
 */
class QuestionMarkNode : public AtomNode {
 public:
  QuestionMarkNode() {}

  void Accept(paracl_parser::Visitor& visitor) const override {
    visitor.Visit(*this);
  }
};

/**
 * Any identifier AST node (only variables supported yet)
 */
class IdNode : public AtomNode {
  std::string value_;

 public:
  IdNode(std::string val) : value_(std::move(val)) {}

  std::string_view GetVarName() const & { return value_; }
  std::string_view GetVarName() const && = delete;

  void Accept(paracl_parser::Visitor& visitor) const override {
    visitor.Visit(*this);
  }
};

/**
 * Integer constant AST node
 */
class IntNode : public AtomNode {
  int value_;

 public:
  IntNode(int val) : value_(val) {}

  int GetValue() const { return value_; }

  void Accept(paracl_parser::Visitor& visitor) const override {
    visitor.Visit(*this);
  }
};

/**
 * Expression in parentheses AST node
 */
class ParenExprNode : public AtomNode {
  std::unique_ptr<ExprNode> expr_;

 public:
  ParenExprNode(std::unique_ptr<ExprNode> expr) : expr_(std::move(expr)) {}
  const ExprNode& GetExprRef() const & { return *expr_; }
  const ExprNode& GetExprRef() const && = delete;

  void Accept(paracl_parser::Visitor& visitor) const override {
    visitor.Visit(*this);
  }
};

/**
 * Unary minus AST node
 */
class UnaryMinusNode : public AtomNode {
  std::unique_ptr<AtomNode> atom_;

 public:
  UnaryMinusNode(std::unique_ptr<AtomNode> atom) : atom_(std::move(atom)) {}
  const AtomNode& GetAtomRef() const & { return *atom_; }
  const AtomNode& GetAtomRef() const && = delete;
  void Accept(paracl_parser::Visitor& visitor) const override {
    visitor.Visit(*this);
  }
};

/**
 * Unary minus AST node
 */
class UnaryPlusNode : public AtomNode {
  std::unique_ptr<AtomNode> atom_;

 public:
  UnaryPlusNode(std::unique_ptr<AtomNode> atom) : atom_(std::move(atom)) {}
  const AtomNode& GetAtomRef() const & { return *atom_; }
  const AtomNode& GetAtomRef() const && = delete;
  void Accept(paracl_parser::Visitor& visitor) const override {
    visitor.Visit(*this);
  }
};

/**
 * Multiplication AST node
 */
class MulNode : public TermNode {
  std::unique_ptr<TermNode> left_;
  std::unique_ptr<AtomNode> right_;

 public:
  MulNode(std::unique_ptr<TermNode> l, std::unique_ptr<AtomNode> r)
      : left_(std::move(l)), right_(std::move(r)) {}
  const TermNode& GetTermRef() const & { return *left_; }
  const TermNode& GetTermRef() const && = delete;
  const AtomNode& GetAtomRef() const & { return *right_; }
  const AtomNode& GetAtomRef() const && = delete;

  void Accept(paracl_parser::Visitor& visitor) const override {
    visitor.Visit(*this);
  }
};

/**
 * Division AST node
 */
class DivNode : public TermNode {
  std::unique_ptr<TermNode> left_;
  std::unique_ptr<AtomNode> right_;

 public:
  DivNode(std::unique_ptr<TermNode> l, std::unique_ptr<AtomNode> r)
      : left_(std::move(l)), right_(std::move(r)) {}

  const TermNode& GetTermRef() const & { return *left_; }
  const TermNode& GetTermRef() const && = delete;
  const AtomNode& GetAtomRef() const & { return *right_; }
  const AtomNode& GetAtomRef() const && = delete;

  void Accept(paracl_parser::Visitor& visitor) const override {
    visitor.Visit(*this);
  }
};

/**
 * Modulo AST node
 */
class ModNode : public TermNode {
  std::unique_ptr<TermNode> left_;
  std::unique_ptr<AtomNode> right_;

 public:
  ModNode(std::unique_ptr<TermNode> l, std::unique_ptr<AtomNode> r)
      : left_(std::move(l)), right_(std::move(r)) {}

  const TermNode& GetTermRef() const & { return *left_; }
  const TermNode& GetTermRef() const && = delete;
  const AtomNode& GetAtomRef() const & { return *right_; }
  const AtomNode& GetAtomRef() const && = delete;

  void Accept(paracl_parser::Visitor& visitor) const override {
    visitor.Visit(*this);
  }
};

/**
 * Addition AST node
 */
class AddNode : public ArithNode {
  std::unique_ptr<ArithNode> left_;
  std::unique_ptr<TermNode> right_;

 public:
  AddNode(std::unique_ptr<ArithNode> l, std::unique_ptr<TermNode> r)
      : left_(std::move(l)), right_(std::move(r)) {}
  const ArithNode& GetArithRef() const & { return *left_; }
  const ArithNode& GetArithRef() const && = delete;
  const TermNode& GetTermRef() const & { return *right_; }
  const TermNode& GetTermRef() const && = delete;

  void Accept(paracl_parser::Visitor& visitor) const override {
    visitor.Visit(*this);
  }
};

/**
 * Substraction AST node
 */
class SubNode : public ArithNode {
  std::unique_ptr<ArithNode> left_;
  std::unique_ptr<TermNode> right_;

 public:
  SubNode(std::unique_ptr<ArithNode> l, std::unique_ptr<TermNode> r)
      : left_(std::move(l)), right_(std::move(r)) {}

  const ArithNode& GetArithRef() const & { return *left_; }
  const ArithNode& GetArithRef() const && = delete;
  const TermNode& GetTermRef() const & { return *right_; }
  const TermNode& GetTermRef() const && = delete;

  void Accept(paracl_parser::Visitor& visitor) const override {
    visitor.Visit(*this);
  }
};

/**
 * AST node for '==' operator
 */
class EqNode : public ExprNode {
  std::unique_ptr<ExprNode> left_;
  std::unique_ptr<ArithNode> right_;

 public:
  EqNode(std::unique_ptr<ExprNode> l, std::unique_ptr<ArithNode> r)
      : left_(std::move(l)), right_(std::move(r)) {}
  const ExprNode& GetExprRef() const & { return *left_; }
  const ExprNode& GetExprRef() const && = delete;
  const ArithNode& GetArithRef() const & { return *right_; }
  const ArithNode& GetArithRef() const && = delete;

  void Accept(paracl_parser::Visitor& visitor) const override {
    visitor.Visit(*this);
  }
};

/**
 * AST node for '!=' operator
 */
class NeqNode : public ExprNode {
  std::unique_ptr<ExprNode> left_;
  std::unique_ptr<ArithNode> right_;

 public:
  NeqNode(std::unique_ptr<ExprNode> l, std::unique_ptr<ArithNode> r)
      : left_(std::move(l)), right_(std::move(r)) {}
  const ExprNode& GetExprRef() const & { return *left_; }
  const ExprNode& GetExprRef() const && = delete;
  const ArithNode& GetArithRef() const & { return *right_; }
  const ArithNode& GetArithRef() const && = delete;

  void Accept(paracl_parser::Visitor& visitor) const override {
    visitor.Visit(*this);
  }
};

/**
 * AST node for '<' operator
 */
class LtNode : public ExprNode {
  std::unique_ptr<ExprNode> left_;
  std::unique_ptr<ArithNode> right_;

 public:
  LtNode(std::unique_ptr<ExprNode> l, std::unique_ptr<ArithNode> r)
      : left_(std::move(l)), right_(std::move(r)) {}

  const ExprNode& GetExprRef() const & { return *left_; }
  const ExprNode& GetExprRef() const && = delete;
  const ArithNode& GetArithRef() const & { return *right_; }
  const ArithNode& GetArithRef() const && = delete;

  void Accept(paracl_parser::Visitor& visitor) const override {
    visitor.Visit(*this);
  }
};

/**
 * AST node for '>' operator
 */
class GtNode : public ExprNode {
  std::unique_ptr<ExprNode> left_;
  std::unique_ptr<ArithNode> right_;

 public:
  GtNode(std::unique_ptr<ExprNode> l, std::unique_ptr<ArithNode> r)
      : left_(std::move(l)), right_(std::move(r)) {}

  const ExprNode& GetExprRef() const & { return *left_; }
  const ExprNode& GetExprRef() const && = delete;
  const ArithNode& GetArithRef() const & { return *right_; }
  const ArithNode& GetArithRef() const && = delete;

  void Accept(paracl_parser::Visitor& visitor) const override {
    visitor.Visit(*this);
  }
};

/**
 * AST node for '<=' operator
 */
class LteNode : public ExprNode {
  std::unique_ptr<ExprNode> left_;
  std::unique_ptr<ArithNode> right_;

 public:
  LteNode(std::unique_ptr<ExprNode> l, std::unique_ptr<ArithNode> r)
      : left_(std::move(l)), right_(std::move(r)) {}

  const ExprNode& GetExprRef() const & { return *left_; }
  const ExprNode& GetExprRef() const && = delete;
  const ArithNode& GetArithRef() const & { return *right_; }
  const ArithNode& GetArithRef() const && = delete;

  void Accept(paracl_parser::Visitor& visitor) const override {
    visitor.Visit(*this);
  }
};

/**
 * AST node for '>=' operator
 */
class GteNode : public ExprNode {
  std::unique_ptr<ExprNode> left_;
  std::unique_ptr<ArithNode> right_;

 public:
  GteNode(std::unique_ptr<ExprNode> l, std::unique_ptr<ArithNode> r)
      : left_(std::move(l)), right_(std::move(r)) {}

  const ExprNode& GetExprRef() const & { return *left_; }
  const ExprNode& GetExprRef() const && = delete;
  const ArithNode& GetArithRef() const & { return *right_; }
  const ArithNode& GetArithRef() const && = delete;

  void Accept(paracl_parser::Visitor& visitor) const override {
    visitor.Visit(*this);
  }
};

/**
 * AST node for assignment
 */
class AssignmentStmtNode : public ExprNode {
  std::unique_ptr<IdNode> id_;
  std::unique_ptr<ExprNode> value_;

 public:
  AssignmentStmtNode(std::unique_ptr<IdNode> id,
                     std::unique_ptr<ExprNode> value)
      : id_(std::move(id)), value_(std::move(value)) {}

  const IdNode& GetIdRef() const & { return *id_; }
  const IdNode& GetIdRef() const && = delete;
  const ExprNode& GetExprRef() const & { return *value_; }
  const ExprNode& GetExprRef() const && = delete;

  void Accept(paracl_parser::Visitor& visitor) const override {
    visitor.Visit(*this);
  }
};

namespace detail {
class StmtList {
  std::vector<std::unique_ptr<StmtNode>> statements_;

 public:
  StmtList(std::vector<std::unique_ptr<StmtNode>> statements)
      : statements_{std::move(statements)} {}
  void AppendStmt(std::unique_ptr<StmtNode> stmt) {
    statements_.push_back(std::move(stmt));
  }
  auto GetStatements() const & {
    return statements_ |
           std::ranges::views::transform(
               [](const std::unique_ptr<StmtNode>& p) -> const StmtNode& {
                 return *p;
               });
  }
  auto GetStatements() const && = delete;
};
}  // namespace

class ProgramNode : public ASTNode, detail::StmtList {
 public:
  using detail::StmtList::StmtList;
  using detail::StmtList::GetStatements;
  void Accept(paracl_parser::Visitor& visitor) const override {
    visitor.Visit(*this);
  }
};

/**
 * AST node for braced statement block
 */
class BlockNode : public StmtNode, detail::StmtList {
 public:
  using detail::StmtList::StmtList;
  using detail::StmtList::GetStatements;
  void Accept(paracl_parser::Visitor& visitor) const override {
    visitor.Visit(*this);
  }
};

/**
 * AST node for 'if' statemnt
 */
class IfStmtNode : public StmtNode {
  std::unique_ptr<ExprNode> condition_;
  std::unique_ptr<StmtNode> body_;

 public:
  IfStmtNode(std::unique_ptr<ExprNode> l, std::unique_ptr<StmtNode> r)
      : condition_(std::move(l)), body_(std::move(r)) {}

  const ExprNode& GetCondRef() const & { return *condition_; }
  const ExprNode& GetCondRef() const && = delete;
  const StmtNode& GetBodyRef() const & { return *body_; }
  const StmtNode& GetBodyRef() const && = delete;

  void Accept(paracl_parser::Visitor& visitor) const override {
    visitor.Visit(*this);
  }
};

/**
 * AST node for 'while' statement
 */
class WhileStmtNode : public StmtNode {
  std::unique_ptr<ExprNode> condition_;
  std::unique_ptr<StmtNode> body_;

 public:
  WhileStmtNode(std::unique_ptr<ExprNode> condition,
                std::unique_ptr<StmtNode> body)
      : condition_(std::move(condition)), body_(std::move(body)) {}

  const ExprNode& GetCondRef() const & { return *condition_; }
  const ExprNode& GetCondRef() const && = delete;
  const StmtNode& GetBodyRef() const & { return *body_; }
  const StmtNode& GetBodyRef() const && = delete;

  void Accept(paracl_parser::Visitor& visitor) const override {
    visitor.Visit(*this);
  }
};

/**
 * AST node for 'print' statement
 */
class PrintStmtNode : public StmtNode {
  std::unique_ptr<ExprNode> expr_;

 public:
  PrintStmtNode(std::unique_ptr<ExprNode> expr) : expr_(std::move(expr)) {}

  const ExprNode& GetExprRef() const & { return *expr_; }
  const ExprNode& GetExprRef() const && = delete;

  void Accept(paracl_parser::Visitor& visitor) const override {
    visitor.Visit(*this);
  }
};
