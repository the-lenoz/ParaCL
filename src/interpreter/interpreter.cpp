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

IRV InterpreterVisitor::Eval(const paracl_parser::ASTNode* node) {
  assert(node);

  node->Accept(*this);
  return val_;
}

void InterpreterVisitor::VisitQuestionMarkNode(
    const paracl_parser::QuestionMarkNode* node) {
  assert(node);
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

void InterpreterVisitor::VisitIdNode(const paracl_parser::IdNode* node) {
  assert(node);

  val_ = GetVarValue(node->GetVarName());
}

void InterpreterVisitor::VisitIntNode(const paracl_parser::IntNode* node) {
  assert(node);

  val_ = node->GetValue();
}

void InterpreterVisitor::VisitParenExprNode(
    const paracl_parser::ParenExprNode* node) {
  assert(node);

  const paracl_parser::ExprNode* expr_node = node->GetExprPtr();
  assert(expr_node);

  expr_node->Accept(*this);
}

void InterpreterVisitor::VisitUnaryMinusNode(
    const paracl_parser::UnaryMinusNode* node) {
  assert(node);

  const paracl_parser::ExprNode* expr_node = node->GetAtomPtr();
  assert(expr_node);

  expr_node->Accept(*this);

  val_ = -std::get<int>(val_);
}

void InterpreterVisitor::VisitUnaryPlusNode(
    const paracl_parser::UnaryPlusNode* node) {
  assert(node);

  const paracl_parser::ExprNode* expr_node = node->GetAtomPtr();
  assert(expr_node);

  expr_node->Accept(*this);

  // Do nothing!
}

void InterpreterVisitor::VisitMulNode(const paracl_parser::MulNode* node) {
  assert(node);

  const paracl_parser::TermNode* left = node->GetTermPtr();
  const paracl_parser::AtomNode* right = node->GetAtomPtr();

  assert(left && right);

  int left_res = std::get<int>(Eval(left));
  int right_res = std::get<int>(Eval(right));

  val_ = left_res * right_res;
}

void InterpreterVisitor::VisitDivNode(const paracl_parser::DivNode* node) {
  assert(node);

  const paracl_parser::TermNode* left = node->GetTermPtr();
  const paracl_parser::AtomNode* right = node->GetAtomPtr();

  assert(left && right);

  int left_res = std::get<int>(Eval(left));
  int right_res = std::get<int>(Eval(right));

  if (right_res == 0) {
    throw exception::InterpError{"Division by zero!"};
  }

  val_ = left_res / right_res;
}

void InterpreterVisitor::VisitModNode(const paracl_parser::ModNode* node) {
  assert(node);

  const paracl_parser::TermNode* left = node->GetTermPtr();
  const paracl_parser::AtomNode* right = node->GetAtomPtr();

  assert(left && right);

  int left_res = std::get<int>(Eval(left));
  int right_res = std::get<int>(Eval(right));

  if (right_res == 0) {
    throw exception::InterpError{"Modulo by zero!"};
  }

  val_ = left_res % right_res;
}

void InterpreterVisitor::VisitAddNode(const paracl_parser::AddNode* node) {
  assert(node);

  const paracl_parser::ArithNode* left = node->GetArithPtr();
  const paracl_parser::TermNode* right = node->GetTermPtr();

  assert(left && right);

  int left_res = std::get<int>(Eval(left));
  int right_res = std::get<int>(Eval(right));

  val_ = left_res + right_res;
}

void InterpreterVisitor::VisitSubNode(const paracl_parser::SubNode* node) {
  assert(node);

  const paracl_parser::ArithNode* left = node->GetArithPtr();
  const paracl_parser::TermNode* right = node->GetTermPtr();

  assert(left && right);

  int left_res = std::get<int>(Eval(left));
  int right_res = std::get<int>(Eval(right));

  val_ = left_res - right_res;
}

void InterpreterVisitor::VisitEqNode(const paracl_parser::EqNode* node) {
  assert(node);

  const paracl_parser::ExprNode* left = node->GetExprPtr();
  const paracl_parser::ArithNode* right = node->GetArithPtr();

  assert(left && right);

  int left_res = std::get<int>(Eval(left));
  int right_res = std::get<int>(Eval(right));

  val_ = static_cast<int>(left_res == right_res);
}

void InterpreterVisitor::VisitNeqNode(const paracl_parser::NeqNode* node) {
  assert(node);

  const paracl_parser::ExprNode* left = node->GetExprPtr();
  const paracl_parser::ArithNode* right = node->GetArithPtr();

  assert(left && right);

  int left_res = std::get<int>(Eval(left));
  int right_res = std::get<int>(Eval(right));

  val_ = static_cast<int>(left_res != right_res);
}

void InterpreterVisitor::VisitLtNode(const paracl_parser::LtNode* node) {
  assert(node);

  const paracl_parser::ExprNode* left = node->GetExprPtr();
  const paracl_parser::ArithNode* right = node->GetArithPtr();

  assert(left && right);

  int left_res = std::get<int>(Eval(left));
  int right_res = std::get<int>(Eval(right));

  val_ = static_cast<int>(left_res < right_res);
}

void InterpreterVisitor::VisitGtNode(const paracl_parser::GtNode* node) {
  assert(node);

  const paracl_parser::ExprNode* left = node->GetExprPtr();
  const paracl_parser::ArithNode* right = node->GetArithPtr();

  assert(left && right);

  int left_res = std::get<int>(Eval(left));
  int right_res = std::get<int>(Eval(right));

  val_ = static_cast<int>(left_res > right_res);
}

void InterpreterVisitor::VisitLteNode(const paracl_parser::LteNode* node) {
  assert(node);

  const paracl_parser::ExprNode* left = node->GetExprPtr();
  const paracl_parser::ArithNode* right = node->GetArithPtr();

  assert(left && right);

  int left_res = std::get<int>(Eval(left));
  int right_res = std::get<int>(Eval(right));

  val_ = static_cast<int>(left_res <= right_res);
}

void InterpreterVisitor::VisitGteNode(const paracl_parser::GteNode* node) {
  assert(node);

  const paracl_parser::ExprNode* left = node->GetExprPtr();
  const paracl_parser::ArithNode* right = node->GetArithPtr();

  assert(left && right);

  int left_res = std::get<int>(Eval(left));
  int right_res = std::get<int>(Eval(right));

  val_ = static_cast<int>(left_res >= right_res);
}

void InterpreterVisitor::VisitBlockNode(const paracl_parser::BlockNode* node) {
  assert(node);

  const paracl_parser::BlockNode* left = node->GetBlockPtr();
  const paracl_parser::StmtNode* right = node->GetStmtPtr();

  assert(right);

  if (left) {
    left->Accept(*this);
  }
  right->Accept(*this);
}

void InterpreterVisitor::VisitIfStmtNode(
    const paracl_parser::IfStmtNode* node) {
  assert(node);

  const paracl_parser::ExprNode* left = node->GetExprPtr();
  const paracl_parser::BlockNode* right = node->GetBlockPtr();

  int left_res = std::get<int>(Eval(left));

  if (right && left_res != 0) {
    right->Accept(*this);
  }
}

void InterpreterVisitor::VisitWhileStmtNode(
    const paracl_parser::WhileStmtNode* node) {
  assert(node);

  const paracl_parser::ExprNode* left = node->GetExprPtr();
  const paracl_parser::BlockNode* right = node->GetBlockPtr();

  bool left_res;
  while (right && (left_res = std::get<int>(Eval(left))) != 0) {
    right->Accept(*this);
  }
}

void InterpreterVisitor::VisitPrintStmtNode(
    const paracl_parser::PrintStmtNode* node) {
  assert(node);

  const paracl_parser::ExprNode* expr = node->GetExprPtr();
  assert(expr);

  expr->Accept(*this);

  auto lambda = [](const auto& arg) { std::print("{}", arg); };

  std::visit(lambda, val_);
}

void InterpreterVisitor::VisitAssignmentNode(
    const paracl_parser::AssignmentNode* node) {
  assert(node);

  const paracl_parser::IdNode* left = node->GetIdPtr();
  const paracl_parser::ExprNode* right = node->GetExprPtr();

  assert(left && right);

  int value = std::get<int>(Eval(right));

  SetVarValue(left->GetVarName(), value);
  val_ = value;
}
}  // namespace interpreter
