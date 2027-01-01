module;

#include <boost/graph/adjacency_list.hpp>
#include <boost/graph/graphviz.hpp>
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

  void Visit(
      [[maybe_unused]] const paracl_parser::QuestionMarkNode& node) override {
    constexpr std::string_view name = "?";
    subtree_root_ = boost::add_vertex(Token{std::string(name)}, graph_);
  }

  void Visit(const paracl_parser::IdNode& node) override {
    subtree_root_ =
        boost::add_vertex(Token{std::string(node.GetVarName())}, graph_);
  }

  void Visit(const paracl_parser::IntNode& node) override {
    subtree_root_ =
        boost::add_vertex(Token{std::to_string(node.GetValue())}, graph_);
  }

  void Visit(const paracl_parser::ParenExprNode& node) override {
    const auto& expr = node.GetExprRef();

    constexpr std::string_view name = "ParenExpr";
    const Vertex vertex = boost::add_vertex(Token{std::string(name)}, graph_);

    expr.Accept(*this);
    boost::add_edge(vertex, subtree_root_, graph_);

    subtree_root_ = vertex;
  }

  void Visit(const paracl_parser::UnaryMinusNode& node) override {
    const auto& atom = node.GetAtomRef();

    constexpr std::string_view name = "-";
    const Vertex vertex = boost::add_vertex(Token{std::string(name)}, graph_);

    atom.Accept(*this);
    boost::add_edge(vertex, subtree_root_, graph_);

    subtree_root_ = vertex;
  }

  void Visit(const paracl_parser::UnaryPlusNode& node) override {
    const auto& atom = node.GetAtomRef();

    constexpr std::string_view name = "+";
    const Vertex vertex = boost::add_vertex(Token{std::string(name)}, graph_);

    atom.Accept(*this);
    boost::add_edge(vertex, subtree_root_, graph_);

    subtree_root_ = vertex;
  }

  void Visit(const paracl_parser::MulNode& node) override {
    const auto& left = node.GetTermRef();
    const auto& right = node.GetAtomRef();

    constexpr std::string_view name = "*";
    const Vertex vertex = boost::add_vertex(Token{std::string(name)}, graph_);

    left.Accept(*this);
    boost::add_edge(vertex, subtree_root_, graph_);

    right.Accept(*this);
    boost::add_edge(vertex, subtree_root_, graph_);

    subtree_root_ = vertex;
  }

  void Visit(const paracl_parser::DivNode& node) override {
    const auto& left = node.GetTermRef();
    const auto& right = node.GetAtomRef();

    constexpr std::string_view name = "/";
    const Vertex vertex = boost::add_vertex(Token{std::string(name)}, graph_);

    left.Accept(*this);
    boost::add_edge(vertex, subtree_root_, graph_);

    right.Accept(*this);
    boost::add_edge(vertex, subtree_root_, graph_);

    subtree_root_ = vertex;
  }

  void Visit(const paracl_parser::ModNode& node) override {
    const auto& left = node.GetTermRef();
    const auto& right = node.GetAtomRef();

    constexpr std::string_view name = "%";
    const Vertex vertex = boost::add_vertex(Token{std::string(name)}, graph_);

    left.Accept(*this);
    boost::add_edge(vertex, subtree_root_, graph_);

    right.Accept(*this);
    boost::add_edge(vertex, subtree_root_, graph_);

    subtree_root_ = vertex;
  }

  void Visit(const paracl_parser::AddNode& node) override {
    const auto& left = node.GetArithRef();
    const auto& right = node.GetTermRef();

    constexpr std::string_view name = "+";
    const Vertex vertex = boost::add_vertex(Token{std::string(name)}, graph_);

    left.Accept(*this);
    boost::add_edge(vertex, subtree_root_, graph_);

    right.Accept(*this);
    boost::add_edge(vertex, subtree_root_, graph_);

    subtree_root_ = vertex;
  }

  void Visit(const paracl_parser::SubNode& node) override {
    const auto& left = node.GetArithRef();
    const auto& right = node.GetTermRef();

    constexpr std::string_view name = "-";
    const Vertex vertex = boost::add_vertex(Token{std::string(name)}, graph_);

    left.Accept(*this);
    boost::add_edge(vertex, subtree_root_, graph_);

    right.Accept(*this);
    boost::add_edge(vertex, subtree_root_, graph_);

    subtree_root_ = vertex;
  }

  void Visit(const paracl_parser::EqNode& node) override {
    const auto& left = node.GetExprRef();
    const auto& right = node.GetArithRef();

    constexpr std::string_view name = "==";
    const Vertex vertex = boost::add_vertex(Token{std::string(name)}, graph_);

    left.Accept(*this);
    boost::add_edge(vertex, subtree_root_, graph_);

    right.Accept(*this);
    boost::add_edge(vertex, subtree_root_, graph_);

    subtree_root_ = vertex;
  }

  void Visit(const paracl_parser::NeqNode& node) override {
    const auto& left = node.GetExprRef();
    const auto& right = node.GetArithRef();

    constexpr std::string_view name = "!=";
    const Vertex vertex = boost::add_vertex(Token{std::string(name)}, graph_);

    left.Accept(*this);
    boost::add_edge(vertex, subtree_root_, graph_);

    right.Accept(*this);
    boost::add_edge(vertex, subtree_root_, graph_);

    subtree_root_ = vertex;
  }

  void Visit(const paracl_parser::LtNode& node) override {
    const auto& left = node.GetExprRef();
    const auto& right = node.GetArithRef();

    constexpr std::string_view name = "<";
    const Vertex vertex = boost::add_vertex(Token{std::string(name)}, graph_);

    left.Accept(*this);
    boost::add_edge(vertex, subtree_root_, graph_);

    right.Accept(*this);
    boost::add_edge(vertex, subtree_root_, graph_);

    subtree_root_ = vertex;
  }

  void Visit(const paracl_parser::GtNode& node) override {
    const auto& left = node.GetExprRef();
    const auto& right = node.GetArithRef();

    constexpr std::string_view name = ">";
    const Vertex vertex = boost::add_vertex(Token{std::string(name)}, graph_);

    left.Accept(*this);
    boost::add_edge(vertex, subtree_root_, graph_);

    right.Accept(*this);
    boost::add_edge(vertex, subtree_root_, graph_);

    subtree_root_ = vertex;
  }

  void Visit(const paracl_parser::LteNode& node) override {
    const auto& left = node.GetExprRef();
    const auto& right = node.GetArithRef();

    constexpr std::string_view name = "<=";
    const Vertex vertex = boost::add_vertex(Token{std::string(name)}, graph_);

    left.Accept(*this);
    boost::add_edge(vertex, subtree_root_, graph_);

    right.Accept(*this);
    boost::add_edge(vertex, subtree_root_, graph_);

    subtree_root_ = vertex;
  }

  void Visit(const paracl_parser::GteNode& node) override {
    const auto& left = node.GetExprRef();
    const auto& right = node.GetArithRef();

    constexpr std::string_view name = ">=";
    const Vertex vertex = boost::add_vertex(Token{std::string(name)}, graph_);

    left.Accept(*this);
    boost::add_edge(vertex, subtree_root_, graph_);

    right.Accept(*this);
    boost::add_edge(vertex, subtree_root_, graph_);

    subtree_root_ = vertex;
  }

  void Visit(const paracl_parser::ProgramNode& node) override {
    constexpr std::string_view name = "program";
    const Vertex vertex = boost::add_vertex(Token{std::string(name)}, graph_);

    for (const auto& stmt : node.GetStatements()) {
      stmt.Accept(*this);
      boost::add_edge(vertex, subtree_root_, graph_);
    }

    subtree_root_ = vertex;
  }

  void Visit(const paracl_parser::BlockNode& node) override {
    constexpr std::string_view name = "block";
    const Vertex vertex = boost::add_vertex(Token{std::string(name)}, graph_);

    for (const auto& stmt : node.GetStatements()) {
      stmt.Accept(*this);
      boost::add_edge(vertex, subtree_root_, graph_);
    }

    subtree_root_ = vertex;
  }

  void Visit(const paracl_parser::IfStmtNode& node) override {
    const auto& condition = node.GetCondRef();
    const auto& body = node.GetBodyRef();

    constexpr std::string_view name = "if";
    const Vertex vertex = boost::add_vertex(Token{std::string(name)}, graph_);

    condition.Accept(*this);
    boost::add_edge(vertex, subtree_root_, graph_);

    body.Accept(*this);
    boost::add_edge(vertex, subtree_root_, graph_);

    subtree_root_ = vertex;
  }

  void Visit(const paracl_parser::WhileStmtNode& node) override {
    const auto& condition = node.GetCondRef();
    const auto& body = node.GetBodyRef();

    constexpr std::string_view name = "while";
    const Vertex vertex = boost::add_vertex(Token{std::string(name)}, graph_);

    condition.Accept(*this);
    boost::add_edge(vertex, subtree_root_, graph_);

    body.Accept(*this);
    boost::add_edge(vertex, subtree_root_, graph_);

    subtree_root_ = vertex;
  }

  void Visit(const paracl_parser::PrintStmtNode& node) override {
    const auto& expr = node.GetExprRef();

    constexpr std::string_view name = "print";
    const Vertex vertex = boost::add_vertex(Token{std::string(name)}, graph_);

    expr.Accept(*this);
    boost::add_edge(vertex, subtree_root_, graph_);

    subtree_root_ = vertex;
  }

  void Visit(const paracl_parser::AssignmentNode& node) override {
    const auto& id = node.GetIdRef();
    const auto& expr = node.GetExprRef();

    constexpr std::string_view name = "=";
    const Vertex vertex = boost::add_vertex(Token{std::string(name)}, graph_);

    id.Accept(*this);
    boost::add_edge(vertex, subtree_root_, graph_);

    expr.Accept(*this);
    boost::add_edge(vertex, subtree_root_, graph_);

    subtree_root_ = vertex;
  }

 public:
  void WriteDot(std::ostream& out) const {
    boost::write_graphviz(out, graph_,
                          boost::make_label_writer(get(&Token::label, graph_)));
  }
};

void GraphvizDump(std::ostream& out, const paracl_parser::ASTNode& ast) {
  GraphvizDumper dumper;
  ast.Accept(dumper);
  dumper.WriteDot(out);
}

}  // namespace dumper
