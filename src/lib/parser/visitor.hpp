#pragma once

#include "AST_interface.hpp"

namespace paracl_parser {

/**
 * Interface for visiting each node in AST
 */
class Visitor {
 public:
  Visitor() = default;
  virtual ~Visitor() = default;

  virtual void VisitQuestionMarkNode(const QuestionMarkNode* node) = 0;

  virtual void VisitIdNode(const IdNode* node) = 0;

  virtual void VisitIntNode(const IntNode* node) = 0;

  virtual void VisitParenExprNode(const ParenExprNode* node) = 0;

  virtual void VisitUnaryMinusNode(const UnaryMinusNode* node) = 0;

  virtual void VisitUnaryPlusNode(const UnaryPlusNode* node) = 0;

  virtual void VisitMulNode(const MulNode* node) = 0;

  virtual void VisitDivNode(const DivNode* node) = 0;

  virtual void VisitModNode(const ModNode* node) = 0;

  virtual void VisitAddNode(const AddNode* node) = 0;

  virtual void VisitSubNode(const SubNode* node) = 0;

  virtual void VisitEqNode(const EqNode* node) = 0;

  virtual void VisitNeqNode(const NeqNode* node) = 0;

  virtual void VisitLtNode(const LtNode* node) = 0;

  virtual void VisitGtNode(const GtNode* node) = 0;

  virtual void VisitLteNode(const LteNode* node) = 0;

  virtual void VisitGteNode(const GteNode* node) = 0;

  virtual void VisitBlockNode(const BlockNode* node) = 0;

  virtual void VisitIfStmtNode(const IfStmtNode* node) = 0;

  virtual void VisitWhileStmtNode(const WhileStmtNode* node) = 0;

  virtual void VisitPrintStmtNode(const PrintStmtNode* node) = 0;

  virtual void VisitAssignmentNode(const AssignmentNode* node) = 0;
};
}  // namespace paracl_parser
