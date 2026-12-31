%skeleton "lalr1.cc"
%require "3.6"
%language "c++"
%header
%defines

%define api.parser.class {Parser}
%define api.namespace {YY}

%define api.value.type variant
%define api.token.constructor

%define parse.error detailed

%locations
			
%code requires {
    #include <memory>
    #include <iostream>
    #include <utility>
    #include "AST.hpp"
    namespace YY{
      class ParaLexer;
      class Driver;
    } 
}

%code {
    #include "lexer.hpp"
    #include "driver.hpp"
     YY::Parser::symbol_type yylex(YY::Driver &drv) {
       return drv.GetLex().next_token();
    }
}


%token LBRACE
%token RBRACE

%token SEMICOLON

%token IF
%token WHILE
%token PRINT

%token ASSIGN

%token EQ
%token NEQ
%token LT
%token GT
%token LTE
%token GTE

%token PLUS
%token MINUS
%token STAR
%token SLASH
%token PERCENT

%token LPAREN
%token RPAREN

%token QUESTION_MARK

%token <std::string> ID_TOKEN
%token <int> INT_TOKEN

%token END 0 "end of file"

%type <std::vector<std::unique_ptr<StmtNode>>> stmt_list
%type <std::unique_ptr<ExprNode>> logical
			
%type <std::unique_ptr<BlockNode>> block
		
%type <std::unique_ptr<StmtNode>> stmt
%type <std::unique_ptr<IfStmtNode>> if
%type <std::unique_ptr<WhileStmtNode>> while
%type <std::unique_ptr<PrintStmtNode>> print
%type <std::unique_ptr<AssignmentNode>> assignment

%type <std::unique_ptr<ExprNode>> expr
%type <std::unique_ptr<EqNode>> eq
%type <std::unique_ptr<NeqNode>> neq
%type <std::unique_ptr<LtNode>> lt
%type <std::unique_ptr<GtNode>> gt
%type <std::unique_ptr<LteNode>> lte
%type <std::unique_ptr<GteNode>> gte

%type <std::unique_ptr<ArithNode>> arith
%type <std::unique_ptr<AddNode>> add
%type <std::unique_ptr<SubNode>> sub
			
%type <std::unique_ptr<TermNode>> term
%type <std::unique_ptr<MulNode>> mul
%type <std::unique_ptr<DivNode>> div
%type <std::unique_ptr<ModNode>> mod
			
%type <std::unique_ptr<AtomNode>> atom
%type <std::unique_ptr<UnaryMinusNode>> unary_minus
%type <std::unique_ptr<UnaryPlusNode>> unary_plus
%type <std::unique_ptr<ParenExprNode>> paren_expr
%type <std::unique_ptr<QuestionMarkNode>> question_mark
%type <std::unique_ptr<IdNode>> id
%type <std::unique_ptr<IntNode>> number

												
%param { YY::Driver &drv }
			
%%

program:
  stmt_list {   
    drv.GiveAST(std::make_unique<ProgramNode>(std::move($1)));
  };

block:
  LBRACE stmt_list RBRACE {
    $$ = std::make_unique<BlockNode>(std::move($2));
  };

stmt_list:
  /* empty */ {
    $$ = std::vector<std::unique_ptr<StmtNode>>();
  }
  | stmt_list stmt {
    ($1).push_back(std::move($2));
    $$ = std::move($1);
  };

stmt:
  block { $$ = std::move($1); } 
  | if { $$ = std::move($1); }
  | while { $$ = std::move($1); }
  | print { $$ = std::move($1); }
  | expr SEMICOLON { $$ = std::move($1); }
  | error SEMICOLON {
    yyerrok;
    drv.RecoverError(YY::ParseErrorCode::BadStatement, @1,
                     "expected valid statement before ';'");
  };

if:
  IF paren_expr stmt {
    $$ = std::make_unique<IfStmtNode>(std::move($2), std::move($3));
  };
while:
  WHILE paren_expr stmt {
    $$ = std::make_unique<WhileStmtNode>(std::move($2), std::move($3));
  };
print:
  PRINT expr SEMICOLON {
    $$ = std::make_unique<PrintStmtNode>(std::move($2));
  };

expr:
  logical { $$ = std::move($1); }
  | assignment { $$ = std::move($1); };

assignment:	
  id ASSIGN logical {
    $$ = std::make_unique<AssignmentNode>(std::move($1), std::move($3));
  };

logical:	
  arith { $$ = std::move($1); }
  | eq { $$ = std::move($1); }
  | neq { $$ = std::move($1); }
  | lt { $$ = std::move($1); }
  | gt { $$ = std::move($1); }
  | lte { $$ = std::move($1); }
  | gte { $$ = std::move($1); };

eq:		
  logical EQ arith {
    $$ = std::make_unique<EqNode>(std::move($1), std::move($3));
  }
neq:		
  logical NEQ arith {
    $$ = std::make_unique<NeqNode>(std::move($1), std::move($3));
  };
lt:		
  logical LT arith {
    $$ = std::make_unique<LtNode>(std::move($1), std::move($3));
  };
gt:		
  logical GT arith {
    $$ = std::make_unique<GtNode>(std::move($1), std::move($3));
  };
lte:		
  logical LTE arith {
    $$ = std::make_unique<LteNode>(std::move($1), std::move($3));
  };
gte:		
  logical GTE arith {
    $$ = std::make_unique<GteNode>(std::move($1), std::move($3));
  };
arith:
  add { $$ = std::move($1); }
  | sub { $$ = std::move($1); }
  | term { $$ = std::move($1); };
add:
  arith PLUS term {
    $$ = std::make_unique<AddNode>(std::move($1), std::move($3));
  };
sub:
  arith MINUS term {
    $$ = std::make_unique<SubNode>(std::move($1), std::move($3));
  };
term:
  mul { $$ = std::move($1);}
  | div { $$ = std::move($1); }
  | mod { $$ = std::move($1); }
  | atom { $$ = std::move($1); };
mul:		
  term STAR atom {
    $$ = std::make_unique<MulNode>(std::move($1), std::move($3));
  };
div:
  term SLASH atom {
    $$ = std::make_unique<DivNode>(std::move($1), std::move($3));
  };
mod:
  term PERCENT atom {
    $$ = std::make_unique<ModNode>(std::move($1), std::move($3));
  };

atom:
  unary_minus { $$ = std::move($1); }
  | unary_plus { $$ = std::move($1); }
  | paren_expr { $$ = std::move($1); }
  | question_mark { $$ = std::move($1); }
  | number { $$ = std::move($1); }
  | id { $$ = std::move($1); }
unary_minus:
  MINUS atom { $$ = std::make_unique<UnaryMinusNode>(std::move($2)); };
unary_plus:	
  PLUS atom { $$ = std::make_unique<UnaryPlusNode>(std::move($2)); };;
paren_expr:
  LPAREN expr RPAREN {
      $$ = std::make_unique<ParenExprNode>(std::move($2));
  };
question_mark:
  QUESTION_MARK {
    $$ = std::make_unique<QuestionMarkNode>();
  };
id:
  ID_TOKEN {
      $$ = std::make_unique<IdNode>(std::move($1));
  };
number:
  INT_TOKEN {
      $$ = std::make_unique<IntNode>(std::move($1));
  };
%%

void YY::Parser::error(const location_type& loc, const std::string& msg) {
  if (msg.find("unexpected end of file") != std::string::npos ||
    msg.find("$end") != std::string::npos) {
    drv.AddError(YY::ParseErrorCode::UnexpectedEOF, {loc, std::string(msg)});
    return;
  }
  drv.OnSyntaxError(loc, msg);
}
