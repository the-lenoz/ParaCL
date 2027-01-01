module;

#include <cassert>
#include <cstdio>
#include <iostream>
#include <limits>
#include <print>
#include <variant>
#include <charconv>
#include <cctype>
#include <memory>

module interpreter;

import parser;

import exceptions;

namespace interpreter {

int InterpreterVisitor::Eval(const paracl_parser::ASTNode& node) {
  node.Accept(*this);
  return val_;
}

void InterpreterVisitor::Visit(const paracl_parser::QuestionMarkNode& node) {
  std::cin.exceptions(std::ios::badbit);

  std::string user_line;
  if (!std::getline(std::cin, user_line)) {
    throw exception::InterpError{"Error reading user string"};
  }

  size_t line_sz = user_line.size(), start_sym = 0;
  for (; start_sym < line_sz &&
        std::isspace(user_line[start_sym]); ++start_sym) {}

  auto [ptr, err] = std::from_chars(user_line.data() + start_sym,
                                    user_line.data() + line_sz, val_);
  if (err == std::errc::invalid_argument) {
    throw exception::InterpError{"Number not found"};
  } else if (err == std::errc::result_out_of_range) {
    throw exception::InterpError{"Number out of range"};
  }

  const char* end_of_line = user_line.data() + line_sz;
  for (; ptr < end_of_line; ++ptr) {
    if (!isspace(*ptr)) {
      throw exception::InterpError{"Invalid characters"};
    } 
  }
}

void InterpreterVisitor::Visit(const paracl_parser::IdNode& node) {
  val_ = GetVarValue(node.GetVarName());
}

void InterpreterVisitor::Visit(const paracl_parser::IntNode& node) {
  val_ = node.GetValue();
}

void InterpreterVisitor::Visit(const paracl_parser::ParenExprNode& node) {
  const paracl_parser::ExprNode& expr_node = node.GetExprRef();

  expr_node.Accept(*this);
}

void InterpreterVisitor::Visit(const paracl_parser::UnaryMinusNode& node) {
  const paracl_parser::ExprNode& expr_node = node.GetAtomRef();

  expr_node.Accept(*this);

  if (val_ == INT_MIN) {
    throw exception::InterpError{"Overflow during sign change"};
  }
  
  val_ = -val_;
}

void InterpreterVisitor::Visit(const paracl_parser::UnaryPlusNode& node) {
  const paracl_parser::ExprNode& expr_node = node.GetAtomRef();

  expr_node.Accept(*this);

  // Do nothing!
}

void InterpreterVisitor::Visit(const paracl_parser::MulNode& node) {
  const paracl_parser::TermNode& left = node.GetTermRef();
  const paracl_parser::AtomNode& right = node.GetAtomRef();

  int left_res = Eval(left);
  int right_res = Eval(right);

  if (__builtin_mul_overflow(left_res, right_res, &val_)) {
    throw exception::InterpError{"Overflow during multiplication"};
  }
}

void InterpreterVisitor::Visit(const paracl_parser::DivNode& node) {
  const paracl_parser::TermNode& left = node.GetTermRef();
  const paracl_parser::AtomNode& right = node.GetAtomRef();

  int left_res = Eval(left);
  int right_res = Eval(right);

  if (right_res == 0) {
    throw exception::InterpError{"Division by zero"};
  } else if (left_res == INT_MIN && right_res == -1) {
    throw exception::InterpError{"Overflow during division"};
  }

  val_ = left_res / right_res;
}

void InterpreterVisitor::Visit(const paracl_parser::ModNode& node) {
  const paracl_parser::TermNode& left = node.GetTermRef();
  const paracl_parser::AtomNode& right = node.GetAtomRef();

  int left_res = Eval(left);
  int right_res = Eval(right);

  if (right_res == 0) {
    throw exception::InterpError{"Modulo by zero"};
  } else if (left_res == INT_MIN && right_res == -1) {
    throw exception::InterpError{"Overflow during modulo"};
  }

  val_ = left_res % right_res;
}

void InterpreterVisitor::Visit(const paracl_parser::AddNode& node) {
  const paracl_parser::ArithNode& left = node.GetArithRef();
  const paracl_parser::TermNode& right = node.GetTermRef();

  int left_res = Eval(left);
  int right_res = Eval(right);

  if (__builtin_add_overflow(left_res, right_res, &val_)) {
    throw exception::InterpError{"Overflow during addition"};
  }
}

void InterpreterVisitor::Visit(const paracl_parser::SubNode& node) {
  const paracl_parser::ArithNode& left = node.GetArithRef();
  const paracl_parser::TermNode& right = node.GetTermRef();

  int left_res = Eval(left);
  int right_res = Eval(right);

  if (__builtin_sub_overflow(left_res, right_res, &val_)) {
    throw exception::InterpError{"Overflow during subtraction"};
  }
}

void InterpreterVisitor::Visit(const paracl_parser::EqNode& node) {
  const paracl_parser::ExprNode& left = node.GetExprRef();
  const paracl_parser::ArithNode& right = node.GetArithRef();

  int left_res = Eval(left);
  int right_res = Eval(right);

  val_ = static_cast<int>(left_res == right_res);
}

void InterpreterVisitor::Visit(const paracl_parser::NeqNode& node) {
  const paracl_parser::ExprNode& left = node.GetExprRef();
  const paracl_parser::ArithNode& right = node.GetArithRef();

  int left_res = Eval(left);
  int right_res = Eval(right);

  val_ = static_cast<int>(left_res != right_res);
}

void InterpreterVisitor::Visit(const paracl_parser::LtNode& node) {
  const paracl_parser::ExprNode& left = node.GetExprRef();
  const paracl_parser::ArithNode& right = node.GetArithRef();

  int left_res = Eval(left);
  int right_res = Eval(right);

  val_ = static_cast<int>(left_res < right_res);
}

void InterpreterVisitor::Visit(const paracl_parser::GtNode& node) {
  const paracl_parser::ExprNode& left = node.GetExprRef();
  const paracl_parser::ArithNode& right = node.GetArithRef();

  int left_res = Eval(left);
  int right_res = Eval(right);

  val_ = static_cast<int>(left_res > right_res);
}

void InterpreterVisitor::Visit(const paracl_parser::LteNode& node) {
  const paracl_parser::ExprNode& left = node.GetExprRef();
  const paracl_parser::ArithNode& right = node.GetArithRef();

  int left_res = Eval(left);
  int right_res = Eval(right);

  val_ = static_cast<int>(left_res <= right_res);
}

void InterpreterVisitor::Visit(const paracl_parser::GteNode& node) {
  const paracl_parser::ExprNode& left = node.GetExprRef();
  const paracl_parser::ArithNode& right = node.GetArithRef();

  int left_res = Eval(left);
  int right_res = Eval(right);

  val_ = static_cast<int>(left_res >= right_res);
}

void InterpreterVisitor::Visit(const paracl_parser::BlockNode& node) {

  env::EnvCallback callback(environment_);
  
  for (const auto& stmt : node.GetStatements()) {
    stmt.Accept(*this);
  }
}

void InterpreterVisitor::Visit(const paracl_parser::ProgramNode& node) {
  for (const auto& stmt : node.GetStatements()) {
    stmt.Accept(*this);
  }
}

void InterpreterVisitor::Visit(const paracl_parser::IfStmtNode& node) {
  const paracl_parser::ExprNode& left = node.GetCondRef();
  const paracl_parser::StmtNode& right = node.GetBodyRef();

  int left_res = Eval(left);

  if (left_res != 0) {
    right.Accept(*this);
  }
}

void InterpreterVisitor::Visit(const paracl_parser::WhileStmtNode& node) {
  const paracl_parser::ExprNode& left = node.GetCondRef();
  const paracl_parser::StmtNode& right = node.GetBodyRef();

  bool left_res;
  while ((left_res = Eval(left)) != 0) {
    right.Accept(*this);
  }
}

void InterpreterVisitor::Visit(const paracl_parser::PrintStmtNode& node) {
  const paracl_parser::ExprNode& expr = node.GetExprRef();

  expr.Accept(*this);

  std::cout << val_;
}

void InterpreterVisitor::Visit(const paracl_parser::AssignmentStmtNode& node) {
  const paracl_parser::IdNode& left = node.GetIdRef();
  const paracl_parser::ExprNode& right = node.GetExprRef();

  int value = Eval(right);

  auto* var_loc = environment_.FindVar(left.GetVarName());
  if (var_loc == nullptr) {
    environment_.AddVar(left.GetVarName(), value);
  } else {
    *var_loc = value;
  }

  val_ = value;
}
}  // namespace interpreter
