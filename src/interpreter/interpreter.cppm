module;

#include <string>
#include <string_view>

export module interpreter;

import parser;
import environment;
import exceptions;

namespace interpreter {

/**
 * Specific visitor (for interpreter)
 */
export class InterpreterVisitor : public paracl_parser::Visitor {
 public:
  InterpreterVisitor() = default;

  int Eval(const paracl_parser::ASTNode& node);

  int GetVarValue(std::string_view var) {
    auto* var_ptr = environment_.FindVar(var);
    if (!var_ptr) {
      std::string log = "Undeclared Variable " + std::string(var);
      throw exception::InterpError{log.data()};
    }
    return *var_ptr;
  }

  void Visit(const paracl_parser::QuestionMarkNode& node) override;

  void Visit(const paracl_parser::IdNode& node) override;

  void Visit(const paracl_parser::IntNode& node) override;

  void Visit(const paracl_parser::ParenExprNode& node) override;

  void Visit(const paracl_parser::UnaryMinusNode& node) override;

  void Visit(const paracl_parser::UnaryPlusNode& node) override;

  void Visit(const paracl_parser::MulNode& node) override;

  void Visit(const paracl_parser::DivNode& node) override;

  void Visit(const paracl_parser::ModNode& node) override;

  void Visit(const paracl_parser::AddNode& node) override;

  void Visit(const paracl_parser::SubNode& node) override;

  void Visit(const paracl_parser::EqNode& node) override;

  void Visit(const paracl_parser::NeqNode& node) override;

  void Visit(const paracl_parser::LtNode& node) override;

  void Visit(const paracl_parser::GtNode& node) override;

  void Visit(const paracl_parser::LteNode& node) override;

  void Visit(const paracl_parser::GteNode& node) override;

  void Visit(const paracl_parser::ProgramNode& node) override;

  void Visit(const paracl_parser::BlockNode& node) override;

  void Visit(const paracl_parser::IfStmtNode& node) override;

  void Visit(const paracl_parser::WhileStmtNode& node) override;

  void Visit(const paracl_parser::PrintStmtNode& node) override;

  void Visit(const paracl_parser::AssignmentStmtNode& node) override;

 private:
  int val_ = 0;

  env::Environment environment_;
};
}  // namespace interpreter
