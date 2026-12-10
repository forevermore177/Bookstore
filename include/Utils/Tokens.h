#pragma once
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

namespace BOOKSTORE {

enum TokenType {
  // Basic
  QUIT,
  EXIT,
  // User
  SU,
  LOGOUT,
  REGISTER,
  PASSWD,
  USERADD,
  DELETE,
  // Book
  SHOW,
  BUY,
  SELECT,
  MODIFY,
  IMPORT,
  // Log
  SHOW_FINANCE,
  LOG,
  REPORT_FINANCE,
  REPORT_EMPLOYEE,
  // Error
  NONE,
  // Valid
  EMPTY
};

class TokenStream {
private:
  std::vector<std::string> tokens;

public:
  std::size_t cur = 1;
  TokenType first_token;
  TokenStream(const std::string &);
  // the size cnt including tokentype
  size_t sizeis() const;
  std::string peek();
};
}  // namespace BOOKSTORE