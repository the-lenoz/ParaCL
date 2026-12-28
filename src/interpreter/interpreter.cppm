module;

#include <string>
#include <variant>

export module interpreter;

import parser;

import environment;

namespace interpreter {

/**
 * Specific visitor (for interpreter)
 * IRV - Interpreter Return Value
 */
using IRV = std::variant<int>;
export class InterpreterVisitor : public paracl_parser::Visitor {
 public:
  InterpreterVisitor() = default;

  IRV Eval(const paracl_parser::ASTNode* node);

  int GetVarValue(const std::string& var) { return environment[var]; }

  void SetVarValue(const std::string& var, int val) { environment[var] = val; }

  void VisitQuestionMarkNode(
      const paracl_parser::QuestionMarkNode* node) override;

  void VisitIdNode(const paracl_parser::IdNode* node) override;

  void VisitIntNode(const paracl_parser::IntNode* node) override;

  void VisitParenExprNode(const paracl_parser::ParenExprNode* node) override;

  void VisitUnaryMinusNode(const paracl_parser::UnaryMinusNode* node) override;

  void VisitUnaryPlusNode(const paracl_parser::UnaryPlusNode* node) override;

  void VisitMulNode(const paracl_parser::MulNode* node) override;

  void VisitDivNode(const paracl_parser::DivNode* node) override;

  void VisitModNode(const paracl_parser::ModNode* node) override;

  void VisitAddNode(const paracl_parser::AddNode* node) override;

  void VisitSubNode(const paracl_parser::SubNode* node) override;

  void VisitEqNode(const paracl_parser::EqNode* node) override;

  void VisitNeqNode(const paracl_parser::NeqNode* node) override;

  void VisitLtNode(const paracl_parser::LtNode* node) override;

  void VisitGtNode(const paracl_parser::GtNode* node) override;

  void VisitLteNode(const paracl_parser::LteNode* node) override;

  void VisitGteNode(const paracl_parser::GteNode* node) override;

  void VisitBlockNode(const paracl_parser::BlockNode* node) override;

  void VisitIfStmtNode(const paracl_parser::IfStmtNode* node) override;

  void VisitWhileStmtNode(const paracl_parser::WhileStmtNode* node) override;

  void VisitPrintStmtNode(const paracl_parser::PrintStmtNode* node) override;

  void VisitAssignmentNode(
      const paracl_parser::AssignmentNode* node) override;

 private:
  IRV val_;

  env::Environment environment;
};
}  // namespace interpreter
