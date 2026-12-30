module;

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
      const paracl_parser::ASTNode& ast) {
    Comparator comparator;
    ast.Accept(comparator);

    return std::move(comparator.tokens_);
  }

 private:
  void Visit(const paracl_parser::QuestionMarkNode& node) override {
    tokens_->emplace_back(typeid(node));
  }

  void Visit(const paracl_parser::IdNode& node) override {
    tokens_->emplace_back(typeid(node), std::string(node.GetVarName()));
  }

  void Visit(const paracl_parser::IntNode& node) override {
    tokens_->emplace_back(typeid(node), node.GetValue());
  }

  void Visit(const paracl_parser::ParenExprNode& node) override {
    tokens_->emplace_back(typeid(node));

    const auto& expr = node.GetExprRef();
    expr.Accept(*this);
  }

  void Visit(const paracl_parser::UnaryMinusNode& node) override {
    tokens_->emplace_back(typeid(node));

    const auto& atom = node.GetAtomRef();
    atom.Accept(*this);
  }

  void Visit(const paracl_parser::UnaryPlusNode& node) override {
    tokens_->emplace_back(typeid(node));

    const auto& atom = node.GetAtomRef();
    atom.Accept(*this);
  }

  void Visit(const paracl_parser::MulNode& node) override {
    tokens_->emplace_back(typeid(node));

    const auto& term = node.GetTermRef();
    const auto& atom = node.GetAtomRef();
    term.Accept(*this);
    atom.Accept(*this);
  }

  void Visit(const paracl_parser::DivNode& node) override {
    tokens_->emplace_back(typeid(node));

    const auto& term = node.GetTermRef();
    const auto& atom = node.GetAtomRef();
    term.Accept(*this);
    atom.Accept(*this);
  }

  void Visit(const paracl_parser::ModNode& node) override {
    tokens_->emplace_back(typeid(node));

    const auto& term = node.GetTermRef();
    const auto& atom = node.GetAtomRef();
    term.Accept(*this);
    atom.Accept(*this);
  }

  void Visit(const paracl_parser::AddNode& node) override {
    tokens_->emplace_back(typeid(node));

    const auto& arith = node.GetArithRef();
    const auto& term = node.GetTermRef();
    arith.Accept(*this);
    term.Accept(*this);
  }

  void Visit(const paracl_parser::SubNode& node) override {
    tokens_->emplace_back(typeid(node));

    const auto& arith = node.GetArithRef();
    const auto& term = node.GetTermRef();
    arith.Accept(*this);
    term.Accept(*this);
  }

  void Visit(const paracl_parser::EqNode& node) override {
    tokens_->emplace_back(typeid(node));

    const auto& expr = node.GetExprRef();
    const auto& arith = node.GetArithRef();
    expr.Accept(*this);
    arith.Accept(*this);
  }

  void Visit(const paracl_parser::NeqNode& node) override {
    tokens_->emplace_back(typeid(node));

    const auto& expr = node.GetExprRef();
    const auto& arith = node.GetArithRef();
    expr.Accept(*this);
    arith.Accept(*this);
  }

  void Visit(const paracl_parser::LtNode& node) override {
    tokens_->emplace_back(typeid(node));

    const auto& expr = node.GetExprRef();
    const auto& arith = node.GetArithRef();
    expr.Accept(*this);
    arith.Accept(*this);
  }

  void Visit(const paracl_parser::GtNode& node) override {
    tokens_->emplace_back(typeid(node));

    const auto& expr = node.GetExprRef();
    const auto& arith = node.GetArithRef();
    expr.Accept(*this);
    arith.Accept(*this);
  }

  void Visit(const paracl_parser::LteNode& node) override {
    tokens_->emplace_back(typeid(node));

    const auto& expr = node.GetExprRef();
    const auto& arith = node.GetArithRef();
    expr.Accept(*this);
    arith.Accept(*this);
  }

  void Visit(const paracl_parser::GteNode& node) override {
    tokens_->emplace_back(typeid(node));

    const auto& expr = node.GetExprRef();
    const auto& arith = node.GetArithRef();
    expr.Accept(*this);
    arith.Accept(*this);
  }

  void Visit(const paracl_parser::ProgramNode& node) override {
    tokens_->emplace_back(typeid(node));

    for (const auto& stmt : node.GetStatements()) {
      stmt.Accept(*this);
    }
  }

  void Visit(const paracl_parser::BlockNode& node) override {
    tokens_->emplace_back(typeid(node));

    for (const auto& stmt : node.GetStatements()) {
      stmt.Accept(*this);
    }
  }

  void Visit(const paracl_parser::IfStmtNode& node) override {
    tokens_->emplace_back(typeid(node));

    const auto& expr = node.GetCondRef();
    const auto& block = node.GetBodyRef();
    expr.Accept(*this);
    block.Accept(*this);
  }

  void Visit(const paracl_parser::WhileStmtNode& node) override {
    tokens_->emplace_back(typeid(node));

    const auto& expr = node.GetCondRef();
    const auto& block = node.GetBodyRef();
    expr.Accept(*this);
    block.Accept(*this);
  }

  void Visit(const paracl_parser::PrintStmtNode& node) override {
    tokens_->emplace_back(typeid(node));

    const auto& expr = node.GetExprRef();
    expr.Accept(*this);
  }

  void Visit(const paracl_parser::AssignmentNode& node) override {
    tokens_->emplace_back(typeid(node));

    const auto& id = node.GetIdRef();
    const auto& expr = node.GetExprRef();
    id.Accept(*this);
    expr.Accept(*this);
  }

  std::unique_ptr<std::vector<Token>> tokens_ =
      std::make_unique<std::vector<Token>>();
};

}  // namespace unit_test
