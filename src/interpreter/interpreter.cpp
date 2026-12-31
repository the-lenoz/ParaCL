module;

#include <cassert>
#include <cstdio>
#include <iostream>
#include <limits>
#include <print>
#include <variant>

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

  int val = 0;

  try {
    if (!(std::cin >> val)) {
      std::cin.clear();
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(),
                      '\n');  // clearing the rest of the line
      throw exception::InterpError{"Incorrect input format!"};
    }

    int next_symbol = std::cin.get();  // checking next symbol

    if (next_symbol != '\n') {
      std::cin.clear();  // reset flags after failbit
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(),
                      '\n');  // clearing the rest of the line
      throw exception::InterpError{"Incorrect input format!"};
    }
  } catch (const std::ios_base::failure& e) {
    std::println(std::cerr, "Error: {}, code: {}", e.what(), e.code().value());
    std::cin.clear();
  }
  val_ = val;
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

  val_ = left_res * right_res;
}

void InterpreterVisitor::Visit(const paracl_parser::DivNode& node) {
  const paracl_parser::TermNode& left = node.GetTermRef();
  const paracl_parser::AtomNode& right = node.GetAtomRef();

  int left_res = Eval(left);
  int right_res = Eval(right);

  if (right_res == 0) {
    throw exception::InterpError{"Division by zero!"};
  }

  val_ = left_res / right_res;
}

void InterpreterVisitor::Visit(const paracl_parser::ModNode& node) {
  const paracl_parser::TermNode& left = node.GetTermRef();
  const paracl_parser::AtomNode& right = node.GetAtomRef();

  int left_res = Eval(left);
  int right_res = Eval(right);

  if (right_res == 0) {
    throw exception::InterpError{"Modulo by zero!"};
  }

  val_ = left_res % right_res;
}

void InterpreterVisitor::Visit(const paracl_parser::AddNode& node) {
  const paracl_parser::ArithNode& left = node.GetArithRef();
  const paracl_parser::TermNode& right = node.GetTermRef();

  int left_res = Eval(left);
  int right_res = Eval(right);

  val_ = left_res + right_res;
}

void InterpreterVisitor::Visit(const paracl_parser::SubNode& node) {
  const paracl_parser::ArithNode& left = node.GetArithRef();
  const paracl_parser::TermNode& right = node.GetTermRef();

  int left_res = Eval(left);
  int right_res = Eval(right);

  val_ = left_res - right_res;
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
  environment.CreateScope();
  
  for (const auto& stmt : node.GetStatements()) {
    stmt.Accept(*this);
  }

  environment.LeaveScope();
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

  auto* var_loc = environment.FindVar(left.GetVarName());
  if (var_loc == nullptr) {
    environment.AddVar(left.GetVarName(), value);
  } else {
    *var_loc = value;
  }

  val_ = value;
}
}  // namespace interpreter
