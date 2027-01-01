module;

#include <ostream>
#include <print>

module dumper;

import parser;

namespace dumper {

class OneLineDumper : public paracl_parser::Visitor {
  std::ostream& out_;
  size_t indent_ = 0;

  void Visit(
      [[maybe_unused]] const paracl_parser::QuestionMarkNode& node) override {
    std::println(out_, "{:{}}", "?", indent_);
  }

  void Visit(const paracl_parser::IdNode& node) override {
    std::println(out_, "{:{}}paracl_parser::IdNode{{{}}}", "", indent_,
                 node.GetVarName());
  }

  void Visit(const paracl_parser::IntNode& node) override {
    std::println(out_, "{:{}}paracl_parser::IntNode{{{}}}", "", indent_,
                 node.GetValue());
  }

  void Visit(const paracl_parser::ParenExprNode& node) override {
    const auto& expr = node.GetExprRef();

    std::println(out_, "{:{}}paracl_parser::ParenExprNode:", "", indent_);
    indent_ += 2;

    expr.Accept(*this);

    indent_ -= 2;
  }

  void Visit(const paracl_parser::UnaryMinusNode& node) override {
    const auto& atom = node.GetAtomRef();

    std::println(out_, "{:{}}paracl_parser::UnaryMinusNode:", "", indent_);
    indent_ += 2;

    atom.Accept(*this);

    indent_ -= 2;
  }

  void Visit(const paracl_parser::UnaryPlusNode& node) override {
    const auto& atom = node.GetAtomRef();

    std::println(out_, "{:{}}paracl_parser::UnaryPlusNode:", "", indent_);
    indent_ += 2;

    atom.Accept(*this);

    indent_ -= 2;
  }

  void Visit(const paracl_parser::MulNode& node) override {
    const auto& term = node.GetTermRef();
    const auto& atom = node.GetAtomRef();

    std::println(out_, "{:{}}paracl_parser::MulNode:", "", indent_);
    indent_ += 2;

    term.Accept(*this);
    atom.Accept(*this);

    indent_ -= 2;
  }

  void Visit(const paracl_parser::DivNode& node) override {
    const auto& term = node.GetTermRef();
    const auto& atom = node.GetAtomRef();

    std::println(out_, "{:{}}paracl_parser::DivNode:", "", indent_);
    indent_ += 2;

    term.Accept(*this);
    atom.Accept(*this);

    indent_ -= 2;
  }

  void Visit(const paracl_parser::ModNode& node) override {
    const auto& term = node.GetTermRef();
    const auto& atom = node.GetAtomRef();

    std::println(out_, "{:{}}paracl_parser::ModNode:", "", indent_);
    indent_ += 2;

    term.Accept(*this);
    atom.Accept(*this);

    indent_ -= 2;
  }

  void Visit(const paracl_parser::AddNode& node) override {
    const auto& arith = node.GetArithRef();
    const auto& term = node.GetTermRef();

    std::println(out_, "{:{}}paracl_parser::AddNode:", "", indent_);
    indent_ += 2;

    arith.Accept(*this);
    term.Accept(*this);

    indent_ -= 2;
  }

  void Visit(const paracl_parser::SubNode& node) override {
    const auto& arith = node.GetArithRef();
    const auto& term = node.GetTermRef();

    std::println(out_, "{:{}}paracl_parser::SubNode:", "", indent_);
    indent_ += 2;

    arith.Accept(*this);
    term.Accept(*this);

    indent_ -= 2;
  }

  void Visit(const paracl_parser::EqNode& node) override {
    const auto& expr = node.GetExprRef();
    const auto& arith = node.GetArithRef();

    std::println(out_, "{:{}}paracl_parser::EqNode:", "", indent_);
    indent_ += 2;

    expr.Accept(*this);
    arith.Accept(*this);

    indent_ -= 2;
  }

  void Visit(const paracl_parser::NeqNode& node) override {
    const auto& expr = node.GetExprRef();
    const auto& arith = node.GetArithRef();

    std::println(out_, "{:{}}paracl_parser::NeqNode:", "", indent_);
    indent_ += 2;

    expr.Accept(*this);
    arith.Accept(*this);

    indent_ -= 2;
  }

  void Visit(const paracl_parser::LtNode& node) override {
    const auto& expr = node.GetExprRef();
    const auto& arith = node.GetArithRef();

    std::println(out_, "{:{}}paracl_parser::LtNode:", "", indent_);
    indent_ += 2;

    expr.Accept(*this);
    arith.Accept(*this);

    indent_ -= 2;
  }

  void Visit(const paracl_parser::GtNode& node) override {
    const auto& expr = node.GetExprRef();
    const auto& arith = node.GetArithRef();

    std::println(out_, "{:{}}paracl_parser::GtNode:", "", indent_);
    indent_ += 2;

    expr.Accept(*this);
    arith.Accept(*this);

    indent_ -= 2;
  }

  void Visit(const paracl_parser::LteNode& node) override {
    const auto& expr = node.GetExprRef();
    const auto& arith = node.GetArithRef();

    std::println(out_, "{:{}}paracl_parser::LteNode:", "", indent_);
    indent_ += 2;

    expr.Accept(*this);
    arith.Accept(*this);

    indent_ -= 2;
  }

  void Visit(const paracl_parser::GteNode& node) override {
    const auto& expr = node.GetExprRef();
    const auto& arith = node.GetArithRef();

    std::println(out_, "{:{}}paracl_parser::GteNode:", "", indent_);
    indent_ += 2;

    expr.Accept(*this);
    arith.Accept(*this);

    indent_ -= 2;
  }

  void Visit(const paracl_parser::ProgramNode& node) override {
    std::println(out_, "{:{}}paracl_parser::ProgramNode:", "", indent_);
    indent_ += 2;

    for (const auto& stmt : node.GetStatements()) {
      stmt.Accept(*this);
    }

    indent_ -= 2;
  }

  void Visit(const paracl_parser::BlockNode& node) override {
    std::println(out_, "{:{}}paracl_parser::BlockNode:", "", indent_);
    indent_ += 2;

    for (const auto& stmt : node.GetStatements()) {
      stmt.Accept(*this);
    }

    indent_ -= 2;
  }

  void Visit(const paracl_parser::IfStmtNode& node) override {
    const auto& expr = node.GetCondRef();
    const auto& block = node.GetBodyRef();

    std::println(out_, "{:{}}paracl_parser::IfStmtNode:", "", indent_);
    indent_ += 2;

    expr.Accept(*this);
    block.Accept(*this);

    indent_ -= 2;
  }

  void Visit(const paracl_parser::WhileStmtNode& node) override {
    const auto& expr = node.GetCondRef();
    const auto& block = node.GetBodyRef();

    std::println(out_, "{:{}}paracl_parser::WhileStmtNode:", "", indent_);
    indent_ += 2;

    expr.Accept(*this);
    block.Accept(*this);

    indent_ -= 2;
  }

  void Visit(const paracl_parser::PrintStmtNode& node) override {
    const auto& expr = node.GetExprRef();

    std::println(out_, "{:{}}paracl_parser::PrintStmtNode:", "", indent_);
    indent_ += 2;

    expr.Accept(*this);

    indent_ -= 2;
  }

  void Visit(const paracl_parser::AssignmentNode& node) override {
    const auto& id = node.GetIdRef();
    const auto& expr = node.GetExprRef();

    std::println(out_, "{:{}}paracl_parser::AssignmentStmtNode:", "", indent_);
    indent_ += 2;

    id.Accept(*this);
    expr.Accept(*this);

    indent_ -= 2;
  }

 public:
  explicit OneLineDumper(std::ostream& out) : out_(out) {}
};

void OneLineDump(std::ostream& out, const paracl_parser::ASTNode& ast) {
  OneLineDumper dumper(out);
  ast.Accept(dumper);
}

}  // namespace dumper
