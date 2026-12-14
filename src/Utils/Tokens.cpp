#include "../../include/Utils/Tokens.h"

#include <cstddef>
namespace BOOKSTORE {
TokenStream::TokenStream(const std::string& line) {
  std::string tok = "";
  size_t i = 0, n = line.size();
  while (i < n) {
    // error
    if (line[i] == '\t' || line[i] == '\r') {
      first_token = NONE;
      return;
    }
    else if (line[i] == ' ') {
      if (tok != "") {
        tokens.push_back(tok);
        tok = "";
      }
      else {
        while (i < n && line[i] == ' ') i++;
        if (i >= n) break;
      }
    }
    else {
      tok += line[i];
      i++;
    }
  }
  if (tok != "") {
    tokens.push_back(tok);
  }
  if (tokens.empty()) {
    first_token = EMPTY;
    return;
  }
  else {
    std::string first = tokens[0];
    if (first == "quit") {
      first_token = QUIT;
    }
    else if (first == "exit") {
      first_token = EXIT;
    }
    else if (first == "su") {
      first_token = SU;
    }
    else if (first == "logout") {
      first_token = LOGOUT;
    }
    else if (first == "register") {
      first_token = REGISTER;
    }
    else if (first == "passwd") {
      first_token = PASSWD;
    }
    else if (first == "useradd") {
      first_token = USERADD;
    }
    else if (first == "delete") {
      first_token = DELETE;
    }
    else if (first == "show") {
      if (tokens.size() >= 2 && tokens[1] == "finance") {
        first_token = SHOW_FINANCE;
        cur = 2;
      }
      else {
        first_token = SHOW;
      }
    }
    else if (first == "buy") {
      first_token = BUY;
    }
    else if (first == "select") {
      first_token = SELECT;
    }
    else if (first == "modify") {
      first_token = MODIFY;
    }
    else if (first == "import") {
      first_token = IMPORT;
    }
    else if (first == "log") {
      first_token = LOG;
    }
    else if (first == "report") {
      if (tokens.size() == 1) {
        first_token = NONE;
      }
      else {
        if (tokens[1] == "finance") {
          first_token = REPORT_FINANCE;
          cur = 2;
        }
        else if (tokens[1] == "employee") {
          first_token = REPORT_EMPLOYEE;
          cur = 2;
        }
        else {
          first_token = NONE;
        }
      }
    }
    else {
      first_token = NONE;
    }
  }
}
std::size_t TokenStream::sizeis() const {
  return tokens.size();
}
std::string TokenStream::peek() {
  if (cur >= tokens.size()) return "";
  cur++;
  return tokens[cur - 1];
}
}  // namespace BOOKSTORE