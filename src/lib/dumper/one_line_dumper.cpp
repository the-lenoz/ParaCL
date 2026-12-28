module;

#include <cassert>
#include <ostream>
#include <print>

module dumper;

import parser;

namespace dumper {

class OneLineDumper : public paracl_parser::Visitor {
  std::ostream& out_;
  size_t indent_ = 0;

  void VisitQuestionMarkNode(
      [[maybe_unused]] const paracl_parser::QuestionMarkNode* node) override {
    assert(node);

    std::println(out_, "{:{}}", "?", indent_);
  }

  void VisitIdNode(const paracl_parser::IdNode* node) override {
    assert(node);

    std::println(out_, "{:{}}paracl_parser::IdNode{{{}}}", "", indent_,
                 node->GetVarName());
  }

  void VisitIntNode(const paracl_parser::IntNode* node) override {
    assert(node);

    std::println(out_, "{:{}}paracl_parser::IntNode{{{}}}", "", indent_,
                 node->GetValue());
  }

  void VisitParenExprNode(const paracl_parser::ParenExprNode* node) override {
    assert(node);

    const auto* expr = node->GetExprPtr();

    std::println(out_, "{:{}}paracl_parser::ParenExprNode:", "", indent_);
    indent_ += 2;

    if (expr) expr->Accept(*this);

    indent_ -= 2;
  }

  void VisitUnaryMinusNode(const paracl_parser::UnaryMinusNode* node) override {
    assert(node);

    const auto* atom = node->GetAtomPtr();

    std::println(out_, "{:{}}paracl_parser::UnaryMinusNode:", "", indent_);
    indent_ += 2;

    if (atom) atom->Accept(*this);

    indent_ -= 2;
  }

  void VisitUnaryPlusNode(const paracl_parser::UnaryPlusNode* node) override {
    assert(node);

    const auto* atom = node->GetAtomPtr();

    std::println(out_, "{:{}}paracl_parser::UnaryPlusNode:", "", indent_);
    indent_ += 2;

    if (atom) atom->Accept(*this);

    indent_ -= 2;
  }

  void VisitMulNode(const paracl_parser::MulNode* node) override {
    assert(node);

    const auto* term = node->GetTermPtr();
    const auto* atom = node->GetAtomPtr();

    std::println(out_, "{:{}}paracl_parser::MulNode:", "", indent_);
    indent_ += 2;

    if (term) term->Accept(*this);
    if (atom) atom->Accept(*this);

    indent_ -= 2;
  }

  void VisitDivNode(const paracl_parser::DivNode* node) override {
    assert(node);

    const auto* term = node->GetTermPtr();
    const auto* atom = node->GetAtomPtr();

    std::println(out_, "{:{}}paracl_parser::DivNode:", "", indent_);
    indent_ += 2;

    if (term) term->Accept(*this);
    if (atom) atom->Accept(*this);

    indent_ -= 2;
  }

  void VisitModNode(const paracl_parser::ModNode* node) override {
    assert(node);

    const auto* term = node->GetTermPtr();
    const auto* atom = node->GetAtomPtr();

    std::println(out_, "{:{}}paracl_parser::ModNode:", "", indent_);
    indent_ += 2;

    if (term) term->Accept(*this);
    if (atom) atom->Accept(*this);

    indent_ -= 2;
  }

  void VisitAddNode(const paracl_parser::AddNode* node) override {
    assert(node);

    const auto* arith = node->GetArithPtr();
    const auto* term = node->GetTermPtr();

    std::println(out_, "{:{}}paracl_parser::AddNode:", "", indent_);
    indent_ += 2;

    if (arith) arith->Accept(*this);
    if (term) term->Accept(*this);

    indent_ -= 2;
  }

  void VisitSubNode(const paracl_parser::SubNode* node) override {
    assert(node);

    const auto* arith = node->GetArithPtr();
    const auto* term = node->GetTermPtr();

    std::println(out_, "{:{}}paracl_parser::SubNode:", "", indent_);
    indent_ += 2;

    if (arith) arith->Accept(*this);
    if (term) term->Accept(*this);

    indent_ -= 2;
  }

  void VisitEqNode(const paracl_parser::EqNode* node) override {
    assert(node);

    const auto* expr = node->GetExprPtr();
    const auto* arith = node->GetArithPtr();

    std::println(out_, "{:{}}paracl_parser::EqNode:", "", indent_);
    indent_ += 2;

    if (expr) expr->Accept(*this);
    if (arith) arith->Accept(*this);

    indent_ -= 2;
  }

  void VisitNeqNode(const paracl_parser::NeqNode* node) override {
    assert(node);

    const auto* expr = node->GetExprPtr();
    const auto* arith = node->GetArithPtr();

    std::println(out_, "{:{}}paracl_parser::NeqNode:", "", indent_);
    indent_ += 2;

    if (expr) expr->Accept(*this);
    if (arith) arith->Accept(*this);

    indent_ -= 2;
  }

  void VisitLtNode(const paracl_parser::LtNode* node) override {
    assert(node);

    const auto* expr = node->GetExprPtr();
    const auto* arith = node->GetArithPtr();

    std::println(out_, "{:{}}paracl_parser::LtNode:", "", indent_);
    indent_ += 2;

    if (expr) expr->Accept(*this);
    if (arith) arith->Accept(*this);

    indent_ -= 2;
  }

  void VisitGtNode(const paracl_parser::GtNode* node) override {
    assert(node);

    const auto* expr = node->GetExprPtr();
    const auto* arith = node->GetArithPtr();

    std::println(out_, "{:{}}paracl_parser::GtNode:", "", indent_);
    indent_ += 2;

    if (expr) expr->Accept(*this);
    if (arith) arith->Accept(*this);

    indent_ -= 2;
  }

  void VisitLteNode(const paracl_parser::LteNode* node) override {
    assert(node);

    const auto* expr = node->GetExprPtr();
    const auto* arith = node->GetArithPtr();

    std::println(out_, "{:{}}paracl_parser::LteNode:", "", indent_);
    indent_ += 2;

    if (expr) expr->Accept(*this);
    if (arith) arith->Accept(*this);

    indent_ -= 2;
  }

  void VisitGteNode(const paracl_parser::GteNode* node) override {
    assert(node);

    const auto* expr = node->GetExprPtr();
    const auto* arith = node->GetArithPtr();

    std::println(out_, "{:{}}paracl_parser::GteNode:", "", indent_);
    indent_ += 2;

    if (expr) expr->Accept(*this);
    if (arith) arith->Accept(*this);

    indent_ -= 2;
  }

  void VisitBlockNode(const paracl_parser::BlockNode* node) override {
    assert(node);

    const auto* block = node->GetBlockPtr();
    const auto* stmt = node->GetStmtPtr();

    std::println(out_, "{:{}}paracl_parser::BlockNode:", "", indent_);
    indent_ += 2;

    if (block) block->Accept(*this);
    if (stmt) stmt->Accept(*this);

    indent_ -= 2;
  }

  void VisitIfStmtNode(const paracl_parser::IfStmtNode* node) override {
    assert(node);

    const auto* expr = node->GetExprPtr();
    const auto* block = node->GetBlockPtr();

    std::println(out_, "{:{}}paracl_parser::IfStmtNode:", "", indent_);
    indent_ += 2;

    if (expr) expr->Accept(*this);
    if (block) block->Accept(*this);

    indent_ -= 2;
  }

  void VisitWhileStmtNode(const paracl_parser::WhileStmtNode* node) override {
    assert(node);

    const auto* expr = node->GetExprPtr();
    const auto* block = node->GetBlockPtr();

    std::println(out_, "{:{}}paracl_parser::WhileStmtNode:", "", indent_);
    indent_ += 2;

    if (expr) expr->Accept(*this);
    if (block) block->Accept(*this);

    indent_ -= 2;
  }

  void VisitPrintStmtNode(const paracl_parser::PrintStmtNode* node) override {
    assert(node);

    const auto* expr = node->GetExprPtr();

    std::println(out_, "{:{}}paracl_parser::PrintStmtNode:", "", indent_);
    indent_ += 2;

    if (expr) expr->Accept(*this);

    indent_ -= 2;
  }

  void VisitAssignmentNode(
      const paracl_parser::AssignmentNode* node) override {
    assert(node);

    const auto* id = node->GetIdPtr();
    const auto* expr = node->GetExprPtr();

    std::println(out_, "{:{}}paracl_parser::AssignmentStmtNode:", "", indent_);
    indent_ += 2;

    if (id) id->Accept(*this);
    if (expr) expr->Accept(*this);

    indent_ -= 2;
  }

 public:
  explicit OneLineDumper(std::ostream& out) : out_(out) {}
};

void OneLineDump(std::ostream& out, const paracl_parser::ASTNode* ast) {
  assert(ast);

  OneLineDumper dumper(out);
  ast->Accept(dumper);
}

}  // namespace dumper
