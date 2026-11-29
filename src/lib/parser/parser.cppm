module;

#include "driver.hpp"
#include "parser.tab.hh"

export module parser;

export namespace YY {

using YY::Driver;

using YY::ParseErrorCode;
}  // namespace YY
