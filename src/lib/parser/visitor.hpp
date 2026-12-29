#pragma once

#include "AST_interface.hpp"

namespace paracl_parser {

/**
 * Interface for visiting each node in AST
 */
class Visitor {
 public:

  virtual ~Visitor() = default;

  virtual void Visit(const QuestionMarkNode& node) = 0;

  virtual void Visit(const IdNode& node) = 0;

  virtual void Visit(const IntNode& node) = 0;

  virtual void Visit(const ParenExprNode& node) = 0;

  virtual void Visit(const UnaryMinusNode& node) = 0;

  virtual void Visit(const UnaryPlusNode& node) = 0;

  virtual void Visit(const MulNode& node) = 0;

  virtual void Visit(const DivNode& node) = 0;

  virtual void Visit(const ModNode& node) = 0;

  virtual void Visit(const AddNode& node) = 0;

  virtual void Visit(const SubNode& node) = 0;

  virtual void Visit(const EqNode& node) = 0;

  virtual void Visit(const NeqNode& node) = 0;

  virtual void Visit(const LtNode& node) = 0;

  virtual void Visit(const GtNode& node) = 0;

  virtual void Visit(const LteNode& node) = 0;

  virtual void Visit(const GteNode& node) = 0;

  virtual void Visit(const ProgramNode& node) = 0;

  virtual void Visit(const BlockNode& node) = 0;

  virtual void Visit(const IfStmtNode& node) = 0;

  virtual void Visit(const WhileStmtNode& node) = 0;

  virtual void Visit(const PrintStmtNode& node) = 0;

  virtual void Visit(const AssignmentStmtNode& node) = 0;
};
}  // namespace paracl_parser
