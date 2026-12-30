module;

#include <fstream>
#include <iostream>
#include <memory>
#include <string>

export module execute_file;

import parser;
import interpreter;
import file_management;
import dumper;

namespace interpreter {

export int ExecuteFile(const std::string& input_path) {
  std::ifstream input_stream =
      file_manager::FileManager::OpenStream(input_path);

  paracl_parser::Driver drv{input_stream};

  drv.Parse();

  if (drv.HasErrors()) {
    for (auto& errcode : drv.GetErrorCodes())
      for (auto& err : drv.GetErrorsByCode(errcode))
        std::cerr << "[" << paracl_parser::ErrCodeToStr(errcode) << "] "
#ifdef HERE_IS_ERROR
                  << err.loc
#endif  // HERE_IS_ERROR
                  << ": " << err.message << '\n';
    return 1;
  }

  std::unique_ptr<paracl_parser::ASTNode> root = drv.TakeAST();

  interpreter::InterpreterVisitor interpreter{};

  if (root) {
    root->Accept(interpreter);
  }

  return 0;
}
}  // namespace interpreter
