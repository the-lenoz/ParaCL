#include <CLI/CLI.hpp>
#include <cstddef>
#include <fstream>
#include <iostream>
#include <string>
#include <utility>

import exceptions;
import execute_file;
import repl;

int main(int argc, char** argv) try {
  std::string input_path;
  interpreter::ReplFlags repl_flags{};

  CLI::App app("Interpreter ParaCL");
  argv = app.ensure_utf8(argv);
  CLI::Option* input_file_opt = app.add_option(
      "-f,--input_file,input_file", input_path, "The input code file");
  app.add_flag("-q,--quiet", repl_flags.quiet_output,
               "Don't write a greeting in the repl");
  app.add_flag("-c,--no-colors", repl_flags.no_colors,
               "Don't use color output");
  CLI11_PARSE(app, argc, argv);

  size_t input_file_numbers = input_file_opt->count();

  int error_code = 0;
  if (input_file_numbers > 1) {
    throw exception::ParaCLException{"You can choose only one input file!",
                                     exception::ErrorCode::kInputFlags};
  } else if (input_file_numbers == 1) {
    error_code = interpreter::ExecuteFile(input_path);
  } else {
    error_code = interpreter::REPL(repl_flags);
  }

  return error_code;
} catch (const exception::ParaCLError& e) {
  std::cerr << e.what() << '\n';
  exception::LogParaCLError(e.GetLocation());
} catch (const std::ios_base::failure& e) {
  std::cerr << e.what() << '\n';
  std::cin.clear();
}
