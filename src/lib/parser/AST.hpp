#pragma once

#include <memory>
#include <string>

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
    visitor.VisitQuestionMarkNode(this);
  }
};

/**
 * Any identifier AST node (only variables supported yet)
 */
class IdNode : public AtomNode {
  std::string value_;

 public:
  IdNode(std::string val) : value_(std::move(val)) {}

  const std::string& GetVarName() const { return value_; }

  void Accept(paracl_parser::Visitor& visitor) const override {
    visitor.VisitIdNode(this);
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
    visitor.VisitIntNode(this);
  }
};

/**
 * Expression in parentheses AST node
 */
class ParenExprNode : public AtomNode {
  std::unique_ptr<ExprNode> expr_;

 public:
  ParenExprNode(std::unique_ptr<ExprNode> expr) : expr_(std::move(expr)) {}
  const ExprNode* GetExprPtr() const { return expr_.get(); }

  void Accept(paracl_parser::Visitor& visitor) const override {
    visitor.VisitParenExprNode(this);
  }
};

/**
 * Unary minus AST node
 */
class UnaryMinusNode : public AtomNode {
  std::unique_ptr<AtomNode> atom_;

 public:
  UnaryMinusNode(std::unique_ptr<AtomNode> atom) : atom_(std::move(atom)) {}
  const ExprNode* GetAtomPtr() const { return atom_.get(); }
  void Accept(paracl_parser::Visitor& visitor) const override {
    visitor.VisitUnaryMinusNode(this);
  }
};

/**
 * Unary minus AST node
 */
class UnaryPlusNode : public AtomNode {
  std::unique_ptr<AtomNode> atom_;

 public:
  UnaryPlusNode(std::unique_ptr<AtomNode> atom) : atom_(std::move(atom)) {}
  const ExprNode* GetAtomPtr() const { return atom_.get(); }
  void Accept(paracl_parser::Visitor& visitor) const override {
    visitor.VisitUnaryPlusNode(this);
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
  const TermNode* GetTermPtr() const { return left_.get(); }
  const AtomNode* GetAtomPtr() const { return right_.get(); }

  void Accept(paracl_parser::Visitor& visitor) const override {
    visitor.VisitMulNode(this);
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

  const TermNode* GetTermPtr() const { return left_.get(); }
  const AtomNode* GetAtomPtr() const { return right_.get(); }

  void Accept(paracl_parser::Visitor& visitor) const override {
    visitor.VisitDivNode(this);
  }
};


/**
 * Modulo AST node
 */
class ModNode : public TermNode {
  std::unique_ptr<TermNode> left_;
  std::unique_ptr<AtomNode> right_;

 public:
  ModNode(std::unique_ptr<ModNode> l, std::unique_ptr<AtomNode> r)
      : left_(std::move(l)), right_(std::move(r)) {}

  const TermNode* GetTermPtr() const { return left_.get(); }
  const AtomNode* GetAtomPtr() const { return right_.get(); }

  void Accept(paracl_parser::Visitor& visitor) const override {
    visitor.VisitModNode(this);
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
  const ArithNode* GetArithPtr() const { return left_.get(); }
  const TermNode* GetTermPtr() const { return right_.get(); }

  void Accept(paracl_parser::Visitor& visitor) const override {
    visitor.VisitAddNode(this);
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

  const ArithNode* GetArithPtr() const { return left_.get(); }
  const TermNode* GetTermPtr() const { return right_.get(); }

  void Accept(paracl_parser::Visitor& visitor) const override {
    visitor.VisitSubNode(this);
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
  const ExprNode* GetExprPtr() const { return left_.get(); }
  const ArithNode* GetArithPtr() const { return right_.get(); }

  void Accept(paracl_parser::Visitor& visitor) const override {
    visitor.VisitEqNode(this);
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
  const ExprNode* GetExprPtr() const { return left_.get(); }
  const ArithNode* GetArithPtr() const { return right_.get(); }

  void Accept(paracl_parser::Visitor& visitor) const override {
    visitor.VisitNeqNode(this);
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

  const ExprNode* GetExprPtr() const { return left_.get(); }
  const ArithNode* GetArithPtr() const { return right_.get(); }

  void Accept(paracl_parser::Visitor& visitor) const override {
    visitor.VisitLtNode(this);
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

  const ExprNode* GetExprPtr() const { return left_.get(); }
  const ArithNode* GetArithPtr() const { return right_.get(); }

  void Accept(paracl_parser::Visitor& visitor) const override {
    visitor.VisitGtNode(this);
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

  const ExprNode* GetExprPtr() const { return left_.get(); }
  const ArithNode* GetArithPtr() const { return right_.get(); }

  void Accept(paracl_parser::Visitor& visitor) const override {
    visitor.VisitLteNode(this);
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

  const ExprNode* GetExprPtr() const { return left_.get(); }
  const ArithNode* GetArithPtr() const { return right_.get(); }

  void Accept(paracl_parser::Visitor& visitor) const override {
    visitor.VisitGteNode(this);
  }
};

/**
 * AST node for assignment
 */
class AssignmentNode : public ExprNode {
  std::unique_ptr<IdNode> id_;
  std::unique_ptr<ExprNode> value_;

 public:
  AssignmentNode(std::unique_ptr<IdNode> id,
                     std::unique_ptr<ExprNode> value)
      : id_(std::move(id)), value_(std::move(value)) {}

  const IdNode* GetIdPtr() const { return id_.get(); }
  const ExprNode* GetExprPtr() const { return value_.get(); }

  void Accept(paracl_parser::Visitor& visitor) const override {
    visitor.VisitAssignmentNode(this);
  }
};

/**
 * AST node for statement block.
 * if there is only one statement, the
 * left_ field is nullptr
 */
class BlockNode : public ASTNode {
  std::unique_ptr<BlockNode> left_;
  std::unique_ptr<StmtNode> right_;

 public:
  BlockNode(std::unique_ptr<BlockNode> l, std::unique_ptr<StmtNode> r)
      : left_(std::move(l)), right_(std::move(r)) {}
  const BlockNode* GetBlockPtr() const { return left_.get(); }
  const StmtNode* GetStmtPtr() const { return right_.get(); }

  void Accept(paracl_parser::Visitor& visitor) const override {
    visitor.VisitBlockNode(this);
  }
};

/**
 * AST node for 'if' statemnt
 */
class IfStmtNode : public StmtNode {
  std::unique_ptr<ExprNode> condition_;
  std::unique_ptr<BlockNode> body_;

 public:
  IfStmtNode(std::unique_ptr<ExprNode> l, std::unique_ptr<BlockNode> r)
      : condition_(std::move(l)), body_(std::move(r)) {}

  const ExprNode* GetExprPtr() const { return condition_.get(); }
  const BlockNode* GetBlockPtr() const { return body_.get(); }

  void Accept(paracl_parser::Visitor& visitor) const override {
    visitor.VisitIfStmtNode(this);
  }
};

/**
 * AST node for 'while' statement
 */
class WhileStmtNode : public StmtNode {
  std::unique_ptr<ExprNode> condition_;
  std::unique_ptr<BlockNode> body_;

 public:
  WhileStmtNode(std::unique_ptr<ExprNode> condition,
                std::unique_ptr<BlockNode> body)
      : condition_(std::move(condition)), body_(std::move(body)) {}

  const ExprNode* GetExprPtr() const { return condition_.get(); }
  const BlockNode* GetBlockPtr() const { return body_.get(); }

  void Accept(paracl_parser::Visitor& visitor) const override {
    visitor.VisitWhileStmtNode(this);
  }
};

/**
 * AST node for 'print' statement
 */
class PrintStmtNode : public StmtNode {
  std::unique_ptr<ExprNode> expr_;

 public:
  PrintStmtNode(std::unique_ptr<ExprNode> expr) : expr_(std::move(expr)) {}

  const ExprNode* GetExprPtr() const { return expr_.get(); }

  void Accept(paracl_parser::Visitor& visitor) const override {
    visitor.VisitPrintStmtNode(this);
  }
};
