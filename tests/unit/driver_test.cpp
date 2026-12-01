#include <gtest/gtest.h>

#include <sstream>
#include <string>
#include <typeinfo>
#include <vector>

import parser;
import test_visitor;

namespace {
using namespace paracl_parser;
using ::testing::TestWithParam;
using ::testing::Values;

using Token = unit_test::Comparator::Token;

struct DriverValue {
  std::string source;
  std::vector<Token> expected;
};

class ParserTestFixture : public TestWithParam<DriverValue> {};

TEST_P(ParserTestFixture, TestLexicalAnalysis) {
  const DriverValue& param = GetParam();
  std::istringstream input{param.source};
  paracl_parser::Driver driver{input};
  driver.Parse();

  const auto ast = driver.TakeAST();
  const auto actual = unit_test::Comparator::CollectTree(ast.get());
  ASSERT_EQ(*actual, param.expected);
}

INSTANTIATE_TEST_SUITE_P(
    Driver, ParserTestFixture,
    Values(DriverValue{"", {}},
           DriverValue{" \t/* comment */ // comment\n", {}},

           DriverValue{"value = ?; print value;",
                       {{typeid(BlockNode)},
                        {typeid(BlockNode)},
                        {typeid(AssignmentStmtNode)},
                        {typeid(IdNode), "value"},
                        {typeid(QuestionMarkNode)},
                        {typeid(PrintStmtNode)},
                        {typeid(IdNode), "value"}}},

           DriverValue{"print 1 + 2 * 3;",
                       {{typeid(BlockNode)},
                        {typeid(PrintStmtNode)},
                        {typeid(AddNode)},
                        {typeid(IntNode), 1},
                        {typeid(MulNode)},
                        {typeid(IntNode), 2},
                        {typeid(IntNode), 3}}},
           DriverValue{"print (1 + 2) * 3;",
                       {{typeid(BlockNode)},
                        {typeid(PrintStmtNode)},
                        {typeid(MulNode)},
                        {typeid(ParenExprNode)},
                        {typeid(AddNode)},
                        {typeid(IntNode), 1},
                        {typeid(IntNode), 2},
                        {typeid(IntNode), 3}}},
           DriverValue{"print 10 - 6 - 2;",
                       {{typeid(BlockNode)},
                        {typeid(PrintStmtNode)},
                        {typeid(SubNode)},
                        {typeid(SubNode)},
                        {typeid(IntNode), 10},
                        {typeid(IntNode), 6},
                        {typeid(IntNode), 2}}},
           DriverValue{"print 24 / 6 / 2;",
                       {{typeid(BlockNode)},
                        {typeid(PrintStmtNode)},
                        {typeid(DivNode)},
                        {typeid(DivNode)},
                        {typeid(IntNode), 24},
                        {typeid(IntNode), 6},
                        {typeid(IntNode), 2}}},
           DriverValue{"print -+x;",
                       {{typeid(BlockNode)},
                        {typeid(PrintStmtNode)},
                        {typeid(UnaryMinusNode)},
                        {typeid(UnaryPlusNode)},
                        {typeid(IdNode), "x"}}},

           DriverValue{"print 1 + 2 == 3 != 4;",
                       {{typeid(BlockNode)},
                        {typeid(PrintStmtNode)},
                        {typeid(NeqNode)},
                        {typeid(EqNode)},
                        {typeid(AddNode)},
                        {typeid(IntNode), 1},
                        {typeid(IntNode), 2},
                        {typeid(IntNode), 3},
                        {typeid(IntNode), 4}}},
           DriverValue{"print a < b; print c >= d;",
                       {{typeid(BlockNode)},
                        {typeid(BlockNode)},
                        {typeid(PrintStmtNode)},
                        {typeid(LtNode)},
                        {typeid(IdNode), "a"},
                        {typeid(IdNode), "b"},
                        {typeid(PrintStmtNode)},
                        {typeid(GteNode)},
                        {typeid(IdNode), "c"},
                        {typeid(IdNode), "d"}}},
           DriverValue{"if (x > 0) { while (x <= 2) { print x; } }",
                       {{typeid(BlockNode)},
                        {typeid(IfStmtNode)},
                        {typeid(ParenExprNode)},
                        {typeid(GtNode)},
                        {typeid(IdNode), "x"},
                        {typeid(IntNode), 0},
                        {typeid(BlockNode)},
                        {typeid(WhileStmtNode)},
                        {typeid(ParenExprNode)},
                        {typeid(LteNode)},
                        {typeid(IdNode), "x"},
                        {typeid(IntNode), 2},
                        {typeid(BlockNode)},
                        {typeid(PrintStmtNode)},
                        {typeid(IdNode), "x"}}},
           DriverValue{"while (0) {}",
                       {{typeid(BlockNode)},
                        {typeid(WhileStmtNode)},
                        {typeid(ParenExprNode)},
                        {typeid(IntNode), 0}}}));

}  // namespace
