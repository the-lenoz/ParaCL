module;

#include <cassert>
#include <memory>
#include <optional>
#include <string>
#include <typeindex>
#include <utility>
#include <variant>
#include <vector>

export module test_visitor;
import parser;

namespace unit_test {

export class Comparator : public paracl_parser::Visitor {
 public:
  struct Token {
    Token(std::type_index type,
          std::optional<std::variant<int, std::string>> extra =
              std::nullopt) noexcept
        : type(type), extra(std::move(extra)) {}

    std::type_index type;
    std::optional<std::variant<int, std::string>> extra;

    bool operator==(const Token&) const = default;
  };

  static std::unique_ptr<std::vector<Token>> CollectTree(
      const paracl_parser::ASTNode* ast) {
    Comparator comparator;
    if (ast) ast->Accept(comparator);

    return std::move(comparator.tokens_);
  }

 private:
  void VisitQuestionMarkNode(
      const paracl_parser::QuestionMarkNode* node) override {
    assert(node);
    tokens_->emplace_back(typeid(*node));
  }

  void VisitIdNode(const paracl_parser::IdNode* node) override {
    assert(node);
    tokens_->emplace_back(typeid(*node), node->GetVarName());
  }

  void VisitIntNode(const paracl_parser::IntNode* node) override {
    assert(node);
    tokens_->emplace_back(typeid(*node), node->GetValue());
  }

  void VisitParenExprNode(const paracl_parser::ParenExprNode* node) override {
    assert(node);
    tokens_->emplace_back(typeid(*node));

    const auto* expr = node->GetExprPtr();
    if (expr) expr->Accept(*this);
  }

  void VisitUnaryMinusNode(const paracl_parser::UnaryMinusNode* node) override {
    assert(node);
    tokens_->emplace_back(typeid(*node));

    const auto* atom = node->GetAtomPtr();
    if (atom) atom->Accept(*this);
  }

  void VisitUnaryPlusNode(const paracl_parser::UnaryPlusNode* node) override {
    assert(node);
    tokens_->emplace_back(typeid(*node));

    const auto* atom = node->GetAtomPtr();
    if (atom) atom->Accept(*this);
  }

  void VisitMulNode(const paracl_parser::MulNode* node) override {
    assert(node);
    tokens_->emplace_back(typeid(*node));

    const auto* term = node->GetTermPtr();
    const auto* atom = node->GetAtomPtr();
    if (term) term->Accept(*this);
    if (atom) atom->Accept(*this);
  }

  void VisitDivNode(const paracl_parser::DivNode* node) override {
    assert(node);
    tokens_->emplace_back(typeid(*node));

    const auto* term = node->GetTermPtr();
    const auto* atom = node->GetAtomPtr();
    if (term) term->Accept(*this);
    if (atom) atom->Accept(*this);
  }

  void VisitModNode(const paracl_parser::ModNode* node) override {
    assert(node);
    tokens_->emplace_back(typeid(*node));

    const auto* term = node->GetTermPtr();
    const auto* atom = node->GetAtomPtr();
    if (term) term->Accept(*this);
    if (atom) atom->Accept(*this);
  }

  void VisitAddNode(const paracl_parser::AddNode* node) override {
    assert(node);
    tokens_->emplace_back(typeid(*node));

    const auto* arith = node->GetArithPtr();
    const auto* term = node->GetTermPtr();
    if (arith) arith->Accept(*this);
    if (term) term->Accept(*this);
  }

  void VisitSubNode(const paracl_parser::SubNode* node) override {
    assert(node);
    tokens_->emplace_back(typeid(*node));

    const auto* arith = node->GetArithPtr();
    const auto* term = node->GetTermPtr();
    if (arith) arith->Accept(*this);
    if (term) term->Accept(*this);
  }

  void VisitEqNode(const paracl_parser::EqNode* node) override {
    assert(node);
    tokens_->emplace_back(typeid(*node));

    const auto* expr = node->GetExprPtr();
    const auto* arith = node->GetArithPtr();
    if (expr) expr->Accept(*this);
    if (arith) arith->Accept(*this);
  }

  void VisitNeqNode(const paracl_parser::NeqNode* node) override {
    assert(node);
    tokens_->emplace_back(typeid(*node));

    const auto* expr = node->GetExprPtr();
    const auto* arith = node->GetArithPtr();
    if (expr) expr->Accept(*this);
    if (arith) arith->Accept(*this);
  }

  void VisitLtNode(const paracl_parser::LtNode* node) override {
    assert(node);
    tokens_->emplace_back(typeid(*node));

    const auto* expr = node->GetExprPtr();
    const auto* arith = node->GetArithPtr();
    if (expr) expr->Accept(*this);
    if (arith) arith->Accept(*this);
  }

  void VisitGtNode(const paracl_parser::GtNode* node) override {
    assert(node);
    tokens_->emplace_back(typeid(*node));

    const auto* expr = node->GetExprPtr();
    const auto* arith = node->GetArithPtr();
    if (expr) expr->Accept(*this);
    if (arith) arith->Accept(*this);
  }

  void VisitLteNode(const paracl_parser::LteNode* node) override {
    assert(node);
    tokens_->emplace_back(typeid(*node));

    const auto* expr = node->GetExprPtr();
    const auto* arith = node->GetArithPtr();
    if (expr) expr->Accept(*this);
    if (arith) arith->Accept(*this);
  }

  void VisitGteNode(const paracl_parser::GteNode* node) override {
    assert(node);
    tokens_->emplace_back(typeid(*node));

    const auto* expr = node->GetExprPtr();
    const auto* arith = node->GetArithPtr();
    if (expr) expr->Accept(*this);
    if (arith) arith->Accept(*this);
  }

  void VisitBlockNode(const paracl_parser::BlockNode* node) override {
    assert(node);
    tokens_->emplace_back(typeid(*node));

    const auto* block = node->GetBlockPtr();
    const auto* stmt = node->GetStmtPtr();
    if (block) block->Accept(*this);
    if (stmt) stmt->Accept(*this);
  }

  void VisitIfStmtNode(const paracl_parser::IfStmtNode* node) override {
    assert(node);
    tokens_->emplace_back(typeid(*node));

    const auto* expr = node->GetExprPtr();
    const auto* block = node->GetBlockPtr();
    if (expr) expr->Accept(*this);
    if (block) block->Accept(*this);
  }

  void VisitWhileStmtNode(const paracl_parser::WhileStmtNode* node) override {
    assert(node);
    tokens_->emplace_back(typeid(*node));

    const auto* expr = node->GetExprPtr();
    const auto* block = node->GetBlockPtr();
    if (expr) expr->Accept(*this);
    if (block) block->Accept(*this);
  }

  void VisitPrintStmtNode(const paracl_parser::PrintStmtNode* node) override {
    assert(node);
    tokens_->emplace_back(typeid(*node));

    const auto* expr = node->GetExprPtr();
    if (expr) expr->Accept(*this);
  }

  void VisitAssignmentNode(
      const paracl_parser::AssignmentNode* node) override {
    assert(node);
    tokens_->emplace_back(typeid(*node));

    const auto* id = node->GetIdPtr();
    const auto* expr = node->GetExprPtr();
    if (id) id->Accept(*this);
    if (expr) expr->Accept(*this);
  }

  std::unique_ptr<std::vector<Token>> tokens_ =
      std::make_unique<std::vector<Token>>();
};

}  // namespace unit_test
