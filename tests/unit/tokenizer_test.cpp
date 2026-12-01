#include <gtest/gtest.h>

#include <cstddef>
#include <ostream>
#include <sstream>
#include <string>
#include <utility>
#include <variant>
#include <vector>

#include "lexer.hpp"
#include "parser.tab.hh"

namespace {

using ::testing::TestWithParam;
using ::testing::Values;
using Token = YY::Parser::token;

struct TokenizerValue {
  std::string source;
  std::vector<YY::Parser::symbol_type> expected;
};

class TokenizerTestFixture : public TestWithParam<TokenizerValue> {};

#ifdef LESHA_IZMENI_ARCHITECTURE
TEST_P(TokenizerTestFixture, TestLexicalAnalysis) {
  const TokenizerValue& param = GetParam();
  std::istringstream input_stream{param.source};
  std::ostringstream output_stream;
  YY::ParaLexer lexer(input_stream, output_stream);
  std::size_t index = 0;

  while (true) {
    YY::Parser::symbol_type symbol;
    const auto kind = lexer.yylex(&symbol.value);
    symbol.kind_ = kind;

    EXPECT_EQ(kind, param.expected[index].kind());
    if (kind == Token::END) {
      break;
    }

    EXPECT_EQ(kind, param.expected[index].value);
    ++index;
  }
}

INSTANTIATE_TEST_SUITE_P(
    Tokenizer, TokenizerTestFixture,
    Values(
        // Assignment and addition.
        TokenizerValue{"a = 12 + b",
                       {{Token::ID_TOKEN, "a"},
                        {Token::ASSIGN},
                        {Token::INT_TOKEN, 12},
                        {Token::PLUS},
                        {Token::ID_TOKEN, "b"},
                        {Token::END}}},

        // Control flow, block delimiters, and input/output tokens.
        TokenizerValue{"if (_count2 <= 0) { while (x != 1) { print ?; } }",
                       {{Token::IF},
                        {Token::LPAREN},
                        {Token::ID_TOKEN, "_count2"},
                        {Token::LTE},
                        {Token::INT_TOKEN, 0},
                        {Token::RPAREN},
                        {Token::LBRACE},
                        {Token::WHILE},
                        {Token::LPAREN},
                        {Token::ID_TOKEN, "x"},
                        {Token::NEQ},
                        {Token::INT_TOKEN, 1},
                        {Token::RPAREN},
                        {Token::LBRACE},
                        {Token::PRINT},
                        {Token::QUESTION_MARK},
                        {Token::SEMICOLON},
                        {Token::RBRACE},
                        {Token::RBRACE},
                        {Token::END}}},

        // Comparison operators adjacent to identifiers.
        TokenizerValue{"x==y x<y x>y x>=y",
                       {{Token::ID_TOKEN, "x"},
                        {Token::EQ},
                        {Token::ID_TOKEN, "y"},
                        {Token::ID_TOKEN, "x"},
                        {Token::LT},
                        {Token::ID_TOKEN, "y"},
                        {Token::ID_TOKEN, "x"},
                        {Token::GT},
                        {Token::ID_TOKEN, "y"},
                        {Token::ID_TOKEN, "x"},
                        {Token::GTE},
                        {Token::ID_TOKEN, "y"},
                        {Token::END}}},

        // Identifiers with keyword prefixes, arithmetic, and comments.
        TokenizerValue{
            "if2 while_ print1 -3/* block comment */*4 / 2 // line comment\r\n",
            {{Token::ID_TOKEN, "if2"},
             {Token::ID_TOKEN, "while_"},
             {Token::ID_TOKEN, "print1"},
             {Token::MINUS},
             {Token::INT_TOKEN, 3},
             {Token::STAR},
             {Token::INT_TOKEN, 4},
             {Token::SLASH},
             {Token::INT_TOKEN, 2},
             {Token::END}}},

        // Empty input and input with only whitespace and comments.
        TokenizerValue{" \t/* block comment */ // line comment\n",
                       {{Token::END}}},
        TokenizerValue{"", {{Token::END}}},

        // Adjacent operators and delimiters, independent of parser syntax.
        TokenizerValue{"=== !=<=>= < >",
                       {{Token::EQ},
                        {Token::ASSIGN},
                        {Token::NEQ},
                        {Token::LTE},
                        {Token::GTE},
                        {Token::LT},
                        {Token::GT},
                        {Token::END}}},
        TokenizerValue{"++--** / /",
                       {{Token::PLUS},
                        {Token::PLUS},
                        {Token::MINUS},
                        {Token::MINUS},
                        {Token::STAR},
                        {Token::STAR},
                        {Token::SLASH},
                        {Token::SLASH},
                        {Token::END}}},
        TokenizerValue{"while?;}if({",
                       {{Token::WHILE},
                        {Token::QUESTION_MARK},
                        {Token::SEMICOLON},
                        {Token::RBRACE},
                        {Token::IF},
                        {Token::LPAREN},
                        {Token::LBRACE},
                        {Token::END}}},

        // Integer and identifier boundaries, and case-sensitive keywords.
        TokenizerValue{"000 42foo 7_bar Z9",
                       {{Token::INT_TOKEN, 0},
                        {Token::INT_TOKEN, 42},
                        {Token::ID_TOKEN, "foo"},
                        {Token::INT_TOKEN, 7},
                        {Token::ID_TOKEN, "_bar"},
                        {Token::ID_TOKEN, "Z9"},
                        {Token::END}}},
        TokenizerValue{"if IF while WHILE print Print",
                       {{Token::IF},
                        {Token::ID_TOKEN, "IF"},
                        {Token::WHILE},
                        {Token::ID_TOKEN, "WHILE"},
                        {Token::PRINT},
                        {Token::ID_TOKEN, "Print"},
                        {Token::END}}},

        // Comments between tokens and at EOF, with mixed whitespace.
        TokenizerValue{"left/* if 17\n? } */right// print 42",
                       {{Token::ID_TOKEN, "left"},
                        {Token::ID_TOKEN, "right"},
                        {Token::END}}},
        TokenizerValue{"2// skip >=\r\n+3",
                       {{Token::INT_TOKEN, 2},
                        {Token::PLUS},
                        {Token::INT_TOKEN, 3},
                        {Token::END}}},
        TokenizerValue{"a\r\n\t7\t? \r{}",
                       {{Token::ID_TOKEN, "a"},
                        {Token::INT_TOKEN, 7},
                        {Token::QUESTION_MARK},
                        {Token::LBRACE},
                        {Token::RBRACE},
                        {Token::END}}}));
#endif

}  // namespace
