module;

#include <iostream>

#include "AST.hpp"
#include "driver.hpp"
#include "parser.tab.hh"

export module parser;

export namespace paracl_parser {

using ::AddNode;
using ::ArithNode;
using ::AssignmentNode;
using ::AssignmentStmtNode;
using ::ASTNode;
using ::AtomNode;
using ::BlockNode;
using ::DivNode;
using ::EqNode;
using ::ExprNode;
using ::GteNode;
using ::GtNode;
using ::IdNode;
using ::IfStmtNode;
using ::IntNode;
using ::LteNode;
using ::LtNode;
using ::ModNode;
using ::MulNode;
using ::NeqNode;
using ::ParenExprNode;
using ::PrintStmtNode;
using ::ProgramNode;
using ::QuestionMarkNode;
using ::StmtNode;
using ::SubNode;
using ::TermNode;
using ::UnaryMinusNode;
using ::UnaryPlusNode;
using ::WhileStmtNode;
using ::paracl_parser::Visitor;
using YY::Driver;
using YY::ParseErrorCode;

template <typename E>
struct EnumNames;

template <>
struct EnumNames<paracl_parser::ParseErrorCode> {
  using E = paracl_parser::ParseErrorCode;
  static constexpr std::array kTable{
      std::pair{E::SyntaxError, std::string_view{"SyntaxError"}},
      std::pair{E::UnexpectedChar, std::string_view{"UnexpectedChar"}},
      std::pair{E::UnexpectedEOF, std::string_view{"UnexpectedEOF"}},
      std::pair{E::BadBlock, std::string_view{"BadBlock"}},
      std::pair{E::BadStatement, std::string_view{"BadStatement"}},
      std::pair{E::BadExpr, std::string_view{"BadExpr"}},
      std::pair{E::IntegerOverflowError,
                std::string_view{"IntegerOverflowError"}},
  };
};

template <typename E>
  requires std::is_enum_v<E>
constexpr std::string_view ErrCodeToStr(E value) {
  for (auto [e, name] : EnumNames<E>::kTable) {
    if (e == value) {
      return name;
    }
  }
  std::unreachable();
}
}  // namespace paracl_parser
