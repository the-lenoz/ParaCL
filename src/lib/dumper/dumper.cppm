module;

#include <ostream>


export module dumper;

import parser;

export namespace dumper {

  void OneLineDump(std::ostream& out, const paracl_parser::ASTNode* ast);
  void GraphvizDump(std::ostream& out, const paracl_parser::ASTNode* ast);

}  // namespace dumper
