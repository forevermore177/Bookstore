// only check the basic grammar
#pragma once
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

#include "../Utils/Common.h"
#include "../Utils/Tokens.h"
namespace BOOKSTORE {

struct ParsedLine {
  TokenType type = TokenType::NONE;
  // in args, there won't exist first token
  std::vector<std::string> args;
  std::vector<std::string> optional_arg;
  // specially for keys
  std::vector<std::string> keywords;
};

ParsedLine Parse(TokenStream&);

struct Rules {
  // cnt counts for the whole size, including first Token.
  int mincnt;
  // -1 is specially designed for the modify operation,
  // and there will be only one (the same) check function.
  int maxcnt;
  std::vector<bool (*)(const std::string&, ParsedLine&)> funcs = {};
};

bool is_UID_or_PWD(const std::string&, ParsedLine&);
bool is_Uname(const std::string&, ParsedLine&);
bool is_ISBN(const std::string&, ParsedLine&);
// true->show; false->modify
bool is_valid_keyword(const std::string&, bool, ParsedLine&);
bool is_book_search(const std::string&, ParsedLine&);
bool is_book_show_arg(const std::string&, ParsedLine&);
bool is_book_modify_arg(const std::string&, ParsedLine&);
bool is_number(const std::string&, ParsedLine&);
bool is_price(const std::string&, ParsedLine&);
bool is_privilege(const std::string&, ParsedLine&);
}  // namespace BOOKSTORE