module;

#include <boost/graph/adjacency_list.hpp>
#include <boost/graph/graphviz.hpp>
#include <cassert>
#include <ostream>
#include <string>
#include <string_view>

module dumper;

import parser;

namespace dumper {

class GraphvizDumper : public paracl_parser::Visitor {
  struct Token {
    std::string label;
  };

  using Graph =
      boost::adjacency_list<boost::vecS, boost::vecS, boost::directedS, Token>;
  using Vertex = Graph::vertex_descriptor;

  Graph graph_;
  Vertex subtree_root_;

  void VisitQuestionMarkNode(
      [[maybe_unused]] const paracl_parser::QuestionMarkNode* node) override {
    assert(node);

    constexpr std::string_view name = "?";
    subtree_root_ = boost::add_vertex(Token{std::string(name)}, graph_);
  }

  void VisitIdNode(const paracl_parser::IdNode* node) override {
    assert(node);

    subtree_root_ = boost::add_vertex(Token{node->GetVarName()}, graph_);
  }

  void VisitIntNode(const paracl_parser::IntNode* node) override {
    assert(node);

    subtree_root_ =
        boost::add_vertex(Token{std::to_string(node->GetValue())}, graph_);
  }

  void VisitParenExprNode(const paracl_parser::ParenExprNode* node) override {
    assert(node);
    const auto* expr = node->GetExprPtr();

    constexpr std::string_view name = "ParenExpr";
    const Vertex vertex = boost::add_vertex(Token{std::string(name)}, graph_);

    if (expr) {
      expr->Accept(*this);
      boost::add_edge(vertex, subtree_root_, graph_);
    }

    subtree_root_ = vertex;
  }

  void VisitUnaryMinusNode(const paracl_parser::UnaryMinusNode* node) override {
    assert(node);
    const auto* atom = node->GetAtomPtr();

    constexpr std::string_view name = "-";
    const Vertex vertex = boost::add_vertex(Token{std::string(name)}, graph_);

    if (atom) {
      atom->Accept(*this);
      boost::add_edge(vertex, subtree_root_, graph_);
    }

    subtree_root_ = vertex;
  }

  void VisitUnaryPlusNode(const paracl_parser::UnaryPlusNode* node) override {
    assert(node);
    const auto* atom = node->GetAtomPtr();

    constexpr std::string_view name = "+";
    const Vertex vertex = boost::add_vertex(Token{std::string(name)}, graph_);

    if (atom) {
      atom->Accept(*this);
      boost::add_edge(vertex, subtree_root_, graph_);
    }

    subtree_root_ = vertex;
  }

  void VisitMulNode(const paracl_parser::MulNode* node) override {
    assert(node);
    const auto* left = node->GetTermPtr();
    const auto* right = node->GetAtomPtr();

    constexpr std::string_view name = "*";
    const Vertex vertex = boost::add_vertex(Token{std::string(name)}, graph_);

    if (left) {
      left->Accept(*this);
      boost::add_edge(vertex, subtree_root_, graph_);
    }

    if (right) {
      right->Accept(*this);
      boost::add_edge(vertex, subtree_root_, graph_);
    }

    subtree_root_ = vertex;
  }

  void VisitDivNode(const paracl_parser::DivNode* node) override {
    assert(node);
    const auto* left = node->GetTermPtr();
    const auto* right = node->GetAtomPtr();

    constexpr std::string_view name = "/";
    const Vertex vertex = boost::add_vertex(Token{std::string(name)}, graph_);

    if (left) {
      left->Accept(*this);
      boost::add_edge(vertex, subtree_root_, graph_);
    }

    if (right) {
      right->Accept(*this);
      boost::add_edge(vertex, subtree_root_, graph_);
    }

    subtree_root_ = vertex;
  }

  void VisitModNode(const paracl_parser::ModNode* node) override {
    assert(node);
    const auto* left = node->GetTermPtr();
    const auto* right = node->GetAtomPtr();

    constexpr std::string_view name = "%";
    const Vertex vertex = boost::add_vertex(Token{std::string(name)}, graph_);

    if (left) {
      left->Accept(*this);
      boost::add_edge(vertex, subtree_root_, graph_);
    }

    if (right) {
      right->Accept(*this);
      boost::add_edge(vertex, subtree_root_, graph_);
    }

    subtree_root_ = vertex;
  }

  void VisitAddNode(const paracl_parser::AddNode* node) override {
    assert(node);
    const auto* left = node->GetArithPtr();
    const auto* right = node->GetTermPtr();

    constexpr std::string_view name = "+";
    const Vertex vertex = boost::add_vertex(Token{std::string(name)}, graph_);

    if (left) {
      left->Accept(*this);
      boost::add_edge(vertex, subtree_root_, graph_);
    }

    if (right) {
      right->Accept(*this);
      boost::add_edge(vertex, subtree_root_, graph_);
    }

    subtree_root_ = vertex;
  }

  void VisitSubNode(const paracl_parser::SubNode* node) override {
    assert(node);
    const auto* left = node->GetArithPtr();
    const auto* right = node->GetTermPtr();

    constexpr std::string_view name = "-";
    const Vertex vertex = boost::add_vertex(Token{std::string(name)}, graph_);

    if (left) {
      left->Accept(*this);
      boost::add_edge(vertex, subtree_root_, graph_);
    }

    if (right) {
      right->Accept(*this);
      boost::add_edge(vertex, subtree_root_, graph_);
    }

    subtree_root_ = vertex;
  }

  void VisitEqNode(const paracl_parser::EqNode* node) override {
    assert(node);
    const auto* left = node->GetExprPtr();
    const auto* right = node->GetArithPtr();

    constexpr std::string_view name = "==";
    const Vertex vertex = boost::add_vertex(Token{std::string(name)}, graph_);

    if (left) {
      left->Accept(*this);
      boost::add_edge(vertex, subtree_root_, graph_);
    }

    if (right) {
      right->Accept(*this);
      boost::add_edge(vertex, subtree_root_, graph_);
    }

    subtree_root_ = vertex;
  }

  void VisitNeqNode(const paracl_parser::NeqNode* node) override {
    assert(node);
    const auto* left = node->GetExprPtr();
    const auto* right = node->GetArithPtr();

    constexpr std::string_view name = "!=";
    const Vertex vertex = boost::add_vertex(Token{std::string(name)}, graph_);

    if (left) {
      left->Accept(*this);
      boost::add_edge(vertex, subtree_root_, graph_);
    }

    if (right) {
      right->Accept(*this);
      boost::add_edge(vertex, subtree_root_, graph_);
    }

    subtree_root_ = vertex;
  }

  void VisitLtNode(const paracl_parser::LtNode* node) override {
    assert(node);
    const auto* left = node->GetExprPtr();
    const auto* right = node->GetArithPtr();

    constexpr std::string_view name = "<";
    const Vertex vertex = boost::add_vertex(Token{std::string(name)}, graph_);

    if (left) {
      left->Accept(*this);
      boost::add_edge(vertex, subtree_root_, graph_);
    }

    if (right) {
      right->Accept(*this);
      boost::add_edge(vertex, subtree_root_, graph_);
    }

    subtree_root_ = vertex;
  }

  void VisitGtNode(const paracl_parser::GtNode* node) override {
    assert(node);
    const auto* left = node->GetExprPtr();
    const auto* right = node->GetArithPtr();

    constexpr std::string_view name = ">";
    const Vertex vertex = boost::add_vertex(Token{std::string(name)}, graph_);

    if (left) {
      left->Accept(*this);
      boost::add_edge(vertex, subtree_root_, graph_);
    }

    if (right) {
      right->Accept(*this);
      boost::add_edge(vertex, subtree_root_, graph_);
    }

    subtree_root_ = vertex;
  }

  void VisitLteNode(const paracl_parser::LteNode* node) override {
    assert(node);
    const auto* left = node->GetExprPtr();
    const auto* right = node->GetArithPtr();

    constexpr std::string_view name = "<=";
    const Vertex vertex = boost::add_vertex(Token{std::string(name)}, graph_);

    if (left) {
      left->Accept(*this);
      boost::add_edge(vertex, subtree_root_, graph_);
    }

    if (right) {
      right->Accept(*this);
      boost::add_edge(vertex, subtree_root_, graph_);
    }

    subtree_root_ = vertex;
  }

  void VisitGteNode(const paracl_parser::GteNode* node) override {
    assert(node);
    const auto* left = node->GetExprPtr();
    const auto* right = node->GetArithPtr();

    constexpr std::string_view name = ">=";
    const Vertex vertex = boost::add_vertex(Token{std::string(name)}, graph_);

    if (left) {
      left->Accept(*this);
      boost::add_edge(vertex, subtree_root_, graph_);
    }

    if (right) {
      right->Accept(*this);
      boost::add_edge(vertex, subtree_root_, graph_);
    }

    subtree_root_ = vertex;
  }

  void VisitBlockNode(const paracl_parser::BlockNode* node) override {
    assert(node);
    const auto* block = node->GetBlockPtr();
    const auto* stmt = node->GetStmtPtr();

    constexpr std::string_view name = "block";
    const Vertex vertex = boost::add_vertex(Token{std::string(name)}, graph_);

    if (block) {
      block->Accept(*this);
      boost::add_edge(vertex, subtree_root_, graph_);
    }

    if (stmt) {
      stmt->Accept(*this);
      boost::add_edge(vertex, subtree_root_, graph_);
    }

    subtree_root_ = vertex;
  }

  void VisitIfStmtNode(const paracl_parser::IfStmtNode* node) override {
    assert(node);
    const auto* condition = node->GetExprPtr();
    const auto* body = node->GetBlockPtr();

    constexpr std::string_view name = "if";
    const Vertex vertex = boost::add_vertex(Token{std::string(name)}, graph_);

    if (condition) {
      condition->Accept(*this);
      boost::add_edge(vertex, subtree_root_, graph_);
    }

    if (body) {
      body->Accept(*this);
      boost::add_edge(vertex, subtree_root_, graph_);
    }

    subtree_root_ = vertex;
  }

  void VisitWhileStmtNode(const paracl_parser::WhileStmtNode* node) override {
    assert(node);
    const auto* condition = node->GetExprPtr();
    const auto* body = node->GetBlockPtr();

    constexpr std::string_view name = "while";
    const Vertex vertex = boost::add_vertex(Token{std::string(name)}, graph_);

    if (condition) {
      condition->Accept(*this);
      boost::add_edge(vertex, subtree_root_, graph_);
    }

    if (body) {
      body->Accept(*this);
      boost::add_edge(vertex, subtree_root_, graph_);
    }

    subtree_root_ = vertex;
  }

  void VisitPrintStmtNode(const paracl_parser::PrintStmtNode* node) override {
    assert(node);
    const auto* expr = node->GetExprPtr();

    constexpr std::string_view name = "print";
    const Vertex vertex = boost::add_vertex(Token{std::string(name)}, graph_);

    if (expr) {
      expr->Accept(*this);
      boost::add_edge(vertex, subtree_root_, graph_);
    }

    subtree_root_ = vertex;
  }

  void VisitAssignmentNode(
      const paracl_parser::AssignmentNode* node) override {
    assert(node);
    const auto* id = node->GetIdPtr();
    const auto* expr = node->GetExprPtr();

    constexpr std::string_view name = "=";
    const Vertex vertex = boost::add_vertex(Token{std::string(name)}, graph_);

    if (id) {
      id->Accept(*this);
      boost::add_edge(vertex, subtree_root_, graph_);
    }

    if (expr) {
      expr->Accept(*this);
      boost::add_edge(vertex, subtree_root_, graph_);
    }

    subtree_root_ = vertex;
  }

 public:
  void WriteDot(std::ostream& out) const {
    boost::write_graphviz(out, graph_,
                          boost::make_label_writer(get(&Token::label, graph_)));
  }
};

void GraphvizDump(std::ostream& out, const paracl_parser::ASTNode* ast) {
  assert(ast);

  GraphvizDumper dumper;
  ast->Accept(dumper);
  dumper.WriteDot(out);
}

}  // namespace dumper
