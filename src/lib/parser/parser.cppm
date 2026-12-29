module;

#include "AST.hpp"
#include "driver.hpp"
#include "parser.tab.hh"

export module parser;

export namespace paracl_parser {

using ::AddNode;
using ::ArithNode;
using ::ASTNode;
using ::AtomNode;
using ::BlockNode;
using ::DivNode;
using ::ModNode;
using ::EqNode;
using ::ExprNode;
using ::AssignmentNode;
using ::AssignmentStmtNode;
using ::GteNode;
using ::GtNode;
using ::IdNode;
using ::IfStmtNode;
using ::IntNode;
using ::LteNode;
using ::LtNode;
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

inline std::string_view ErrCodeToStr(paracl_parser::ParseErrorCode errcode) {
  switch (errcode) {
    case paracl_parser::ParseErrorCode::SyntaxError    : return "SyntaxError";
    case paracl_parser::ParseErrorCode::UnexpectedChar : return "UnexpectedChar";
    case paracl_parser::ParseErrorCode::UnexpectedEOF  : return "UnexpectedEOF";
    case paracl_parser::ParseErrorCode::BadBlock       : return "BadBlock";
    case paracl_parser::ParseErrorCode::BadStatement   : return "BadStatement";
    case paracl_parser::ParseErrorCode::BadExpr        : return "BadExpr";
    default: break;
  }

  std::unreachable();
}
}  // namespace paracl_parser
